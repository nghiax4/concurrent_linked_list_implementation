#ifndef CONCURRENTLIST_ALGORITHMS_LOCKFREELIST_HPP
#define CONCURRENTLIST_ALGORITHMS_LOCKFREELIST_HPP

#include <atomic>
#include "concurrentlist/IntSet.hpp"

// Lock-free linked-list implementation of IntSet,
// using compare-and-swap (CAS) instead of any locks.
class LockFreeList : public IntSet {
private:
    struct Node {
        int value;
        // We use uintptr_t, not Node* because C++ doesnt
        // allow bitwise ops on pointers directly
        std::atomic<uintptr_t> next;

        Node(int v) : value(v), next(0) {}
    };

    // The lowest bit of "next" is stolen as the "logically deleted" mark;
    // the remaining bits are the real Node* pointer. Heap-allocated Nodes
    // are pointer-aligned, so a real pointer's lowest bit is always 0 -
    // safe to reuse.
    static constexpr uintptr_t kMarkBit = 1;

    static Node* getPtr(uintptr_t packed) {
        return reinterpret_cast<Node*>(packed & ~kMarkBit);
    }

    static bool getMark(uintptr_t packed) {
        return (packed & kMarkBit) != 0;
    }

    static uintptr_t pack(Node* ptr, bool marked) {
        return reinterpret_cast<uintptr_t>(ptr) | (marked ? kMarkBit : 0);
    }

    Node* head;
    Node* tail;

    struct SearchResult {
        Node* pred;
        Node* curr;
    };

    SearchResult find(int v);

public:
    LockFreeList();

    bool add(int v) override;
    bool remove(int v) override;
    bool contains(int v) override;
};

#endif // CONCURRENTLIST_ALGORITHMS_LOCKFREELIST_HPP
