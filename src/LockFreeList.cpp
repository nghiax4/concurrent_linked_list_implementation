#include "concurrentlist/algorithms/LockFreeList.hpp"
#include <stdexcept>

LockFreeList::LockFreeList() {
    head = new Node(INT_MIN);
    tail = new Node(INT_MAX);
    head->next.store(pack(tail, false));
}

bool LockFreeList::add(int v) {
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
    (void)v;
    throw std::logic_error("not implemented yet");
}

bool LockFreeList::contains(int v) {
    Node* curr = getPtr(head->next.load());

    while (curr->value < v) {
        curr = getPtr(curr->next.load());
    }

    return curr->value == v && !getMark(curr->next.load());
}
