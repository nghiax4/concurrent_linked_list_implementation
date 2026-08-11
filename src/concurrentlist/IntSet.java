package concurrentlist;

/**
 * A set of primitive ints, intended to be implemented by concurrent
 * linked-list algorithms (e.g. fine-grained/hand-over-hand locking,
 * optimistic, lazy, lock-free).
 *
 * All implementations are expected to be safe for concurrent use by
 * multiple threads unless individually documented otherwise.
 */
public interface IntSet {

    /**
     * Adds {@code v} to the set.
     *
     * @return true if the set did not already contain {@code v}
     */
    boolean add(int v);

    /**
     * Removes {@code v} from the set.
     *
     * @return true if the set contained {@code v}
     */
    boolean remove(int v);

    /**
     * @return true if the set contains {@code v}
     */
    boolean contains(int v);
}
