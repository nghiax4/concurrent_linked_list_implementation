#include "concurrentlist/algorithms/FineGrainedListRawMutex.hpp"

#include <climits>

FineGrainedListRawMutex::FineGrainedListRawMutex() {
    head = new Node(INT_MIN);
    tail = new Node(INT_MAX);
    head->next = tail;
}

bool FineGrainedListRawMutex::add(int v) {
    Node* pred = head;
    pred->lock.lock();
    Node* curr = pred->next;
    curr->lock.lock();

    try {
        while (curr->value < v) {
            pred->lock.unlock();
            pred = curr;
            curr = curr->next;
            curr->lock.lock();
        }

        if (curr->value == v) {
            pred->lock.unlock();
            curr->lock.unlock();
            return false;
        }

        Node* newNode = new Node(v);
        newNode->next = curr;
        pred->next = newNode;

        pred->lock.unlock();
        curr->lock.unlock();
        return true;
    } catch (...) {
        pred->lock.unlock();
        curr->lock.unlock();
        throw;
    }
}

bool FineGrainedListRawMutex::remove(int v) {
    Node* pred = head;
    pred->lock.lock();
    Node* curr = pred->next;
    curr->lock.lock();

    try {
        while (curr->value < v) {
            pred->lock.unlock();
            pred = curr;
            curr = curr->next;
            curr->lock.lock();
        }

        if (curr->value != v) {
            pred->lock.unlock();
            curr->lock.unlock();
            return false;
        }

        pred->next = curr->next;

        pred->lock.unlock();
        curr->lock.unlock();
        return true;
    } catch (...) {
        pred->lock.unlock();
        curr->lock.unlock();
        throw;
    }
}

bool FineGrainedListRawMutex::contains(int v) {
    Node* pred = head;
    pred->lock.lock();
    Node* curr = pred->next;
    curr->lock.lock();

    try {
        while (curr->value < v) {
            pred->lock.unlock();
            pred = curr;
            curr = curr->next;
            curr->lock.lock();
        }
        bool found = (curr->value == v);
        pred->lock.unlock();
        curr->lock.unlock();
        return found;
    } catch (...) {
        pred->lock.unlock();
        curr->lock.unlock();
        throw;
    }
}
