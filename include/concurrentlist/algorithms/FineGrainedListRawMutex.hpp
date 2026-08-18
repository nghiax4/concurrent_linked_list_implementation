#ifndef CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLISTRAWMUTEX_HPP
#define CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLISTRAWMUTEX_HPP

#include <mutex>
#include "concurrentlist/IntSet.hpp"

// Fine-grained (hand-over-hand) locking linked-list implementation of
// IntSet, using raw std::mutex lock()/unlock() calls (no RAII wrapper).
class FineGrainedListRawMutex : public IntSet {
private:
    struct Node {
        int value;
        Node* next;
        std::mutex lock;

        // explicit blocks the compiler from implicitly converting a plain int
        // into a Node (e.g. "Node n = 5;" would silently compile without this).
        // It forces every Node to be constructed on purpose: "Node n(5);" or "Node n{5};".
        explicit Node(int v) : value(v), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    FineGrainedListRawMutex();

    bool add(int v) override;
    bool remove(int v) override;
    bool contains(int v) override;
};

#endif // CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLISTRAWMUTEX_HPP
