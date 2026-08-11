package concurrentlist.algorithms;

import concurrentlist.IntSet;

/**
 * PLACEHOLDER / SKELETON — not yet implemented.
 *
 * Intended to be a fine-grained (hand-over-hand) locking linked-list
 * implementation of {@link IntSet}. Node shape and lock coupling protocol
 * are still being designed; do not rely on this class yet.
 */
public class FineGrainedList implements IntSet {

    public FineGrainedList() {
        // TODO: design node shape (sentinel head/tail, per-node locks) and initialize.
    }

    @Override
    public boolean add(int v) {
        // TODO: implement hand-over-hand locking insert.
        throw new UnsupportedOperationException("not implemented yet");
    }

    @Override
    public boolean remove(int v) {
        // TODO: implement hand-over-hand locking removal.
        throw new UnsupportedOperationException("not implemented yet");
    }

    @Override
    public boolean contains(int v) {
        // TODO: implement hand-over-hand locking lookup.
        throw new UnsupportedOperationException("not implemented yet");
    }
}
