#include "concurrentlist/algorithms/LockFreeList.hpp"
#include <stdexcept>

LockFreeList::LockFreeList() {
    head = new Node(INT_MIN);
    tail = new Node(INT_MAX);
    head->next.store(pack(tail, false));
}

bool LockFreeList::add(int v) {
    // Lock-free, not wait-free: a failed CAS here means some other thread's
    // CAS just succeeded, so the list as a whole always makes progress. But
    // this specific thread has no bound on how many times it can lose that
    // race and be forced to retry - under an unlucky enough interleaving it
    // could (in theory) retry forever.
    while (true) {
        Node* pred = head;
        Node* curr = getPtr(head->next.load());

        while (curr->value < v) {
            pred = curr;
            curr = getPtr(curr->next.load());
        }

        if (curr->value == v && !getMark(curr->next.load())) {
            return false;
        }

        Node* newNode = new Node(v);
        newNode->next.store(reinterpret_cast<uintptr_t>(curr));

        uintptr_t expected = reinterpret_cast<uintptr_t>(curr);
        if (pred->next.compare_exchange_weak(expected, reinterpret_cast<uintptr_t>(newNode))) {
            return true;
        }
    }
}

bool LockFreeList::remove(int v) {
    while (true) {
        Node* pred = head;
        Node* curr = getPtr(head->next.load());

        while (curr->value < v) {
            pred = curr;
            curr = getPtr(curr->next.load());
        }

        if (curr->value != v || getMark(curr->next.load())) {
            return false;
        }

        uintptr_t currNext = curr->next.load();
        Node* succ = getPtr(currNext);

        uintptr_t expected = pack(succ, false);
        uintptr_t desired = pack(succ, true);

        if (curr->next.compare_exchange_weak(expected, desired)) {
            // Logical delete succeeded. Whether the unlink succeeds or not
            // doesn't matter, remove()'s job is already done.
            uintptr_t unlinkExpected = pack(curr, false);
            pred->next.compare_exchange_weak(unlinkExpected, pack(succ, false));
            return true;
        }
    }
}

bool LockFreeList::contains(int v) {
    Node* curr = getPtr(head->next.load());

    while (curr->value < v) {
        curr = getPtr(curr->next.load());
    }

    return curr->value == v && !getMark(curr->next.load());
}
