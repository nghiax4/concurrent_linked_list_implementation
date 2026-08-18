#ifndef CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLIST_HPP
#define CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLIST_HPP

#include "concurrentlist/IntSet.hpp"

namespace concurrentlist {
namespace algorithms {

// PLACEHOLDER / SKELETON — not yet implemented.
//
// Fine-grained (hand-over-hand) locking linked-list implementation of
// IntSet. Node shape, member variables, and method bodies are intentionally
// left undesigned here — that's the next step, done by hand.
class FineGrainedList : public concurrentlist::IntSet {
public:
    FineGrainedList();

    bool add(int v) override;
    bool remove(int v) override;
    bool contains(int v) override;
};

} // namespace algorithms
} // namespace concurrentlist

#endif // CONCURRENTLIST_ALGORITHMS_FINEGRAINEDLIST_HPP
