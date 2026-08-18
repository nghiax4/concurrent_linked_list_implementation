#ifndef CONCURRENTLIST_INTSET_HPP
#define CONCURRENTLIST_INTSET_HPP

namespace concurrentlist {

// A set of primitive ints, intended to be implemented by concurrent
// linked-list algorithms (e.g. fine-grained/hand-over-hand locking,
// optimistic, lazy, lock-free).
//
// All implementations are expected to be safe for concurrent use by
// multiple threads unless individually documented otherwise.
class IntSet {
public:
    virtual ~IntSet() = default;

    // Adds v to the set. Returns true if the set did not already contain v.
    virtual bool add(int v) = 0;

    // Removes v from the set. Returns true if the set contained v.
    virtual bool remove(int v) = 0;

    // Returns true if the set contains v.
    virtual bool contains(int v) = 0;
};

} // namespace concurrentlist

#endif // CONCURRENTLIST_INTSET_HPP
