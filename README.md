# concurrent-linked-list

C++ implementations of concurrent linked-list-based sets, built as a learning/portfolio project. Currently implements fine-grained (hand-over-hand) locking and a lock-free CAS-based algorithm; the directory layout leaves room for additional algorithms (coarse-grained, optimistic, lazy, etc.) and additional locking-mechanism variants of the same algorithm, to be added as siblings later.

## API

`IntSet` (`include/concurrentlist/IntSet.hpp`) is the shared abstract base class that every algorithm implements — a set of primitive ints with:

- `add(int v)`
- `remove(int v)`
- `contains(int v)`

`FineGrainedListRawMutex` (`include/concurrentlist/algorithms/FineGrainedListRawMutex.hpp`) is a sorted singly-linked list with sentinel head/tail nodes, using hand-over-hand lock coupling (lock the next node before releasing the current one) so threads working on different parts of the list don't block each other. It uses raw `std::mutex` `lock()`/`unlock()` calls (no RAII wrapper) — a `UniqueLock`-based sibling using RAII locking is planned to compare against it directly.

`LockFreeList` (`include/concurrentlist/algorithms/LockFreeList.hpp`) is a sorted singly-linked list using compare-and-swap (CAS) instead of any locking — correctness comes entirely from CAS retry loops. Deletion marking uses bit-stealing rather than a separate `{Node*, bool}` struct: the lowest bit of each node's `next` pointer is repurposed as a "logically deleted" flag (heap-allocated nodes are pointer-aligned, so that bit is always free), letting a single `std::atomic<uintptr_t>` CAS both traverse and mark atomically. This avoids a real pitfall found on this toolchain — a `std::atomic<{Node*, bool}>` was tested and found to silently fall back to a hidden mutex (`is_lock_free() == false`), which would have defeated the point of a lock-free implementation. Removal is two-phase: a node is first logically deleted (CAS-marked) and then physically unlinked as a best-effort follow-up CAS whose success doesn't matter — other threads may "help" unlink already-marked nodes they encounter later. `LockFreeList` is lock-free but explicitly **not wait-free**: the list as a whole always makes progress, but no individual thread's retry loop has a bound on how many times it can lose a CAS race.

## Building and Running

No build system (CMake, Make) is used — just plain Python scripts that shell out to `g++`. Written for WSL Ubuntu (use `python3`; on some Windows shells the plain `python` command may be needed instead if `python3` resolves to a broken Microsoft Store stub):

```bash
python3 build.py       # compiles everything under src/ (with headers from include/) into out/concurrent_linked_list
python3 test.py        # compiles test/smoke_test.cpp + library sources (excluding main.cpp) into out/smoke_test
python3 benchmark.py   # compiles benchmark/benchmark.cpp + library sources (excluding main.cpp) into out/benchmark
```

`src/main.cpp` is currently just an empty entry point. `test/smoke_test.cpp` is a multithreaded smoke test covering both `FineGrainedListRawMutex` and `LockFreeList`: several threads concurrently `add()` disjoint ranges of values (and, in a second phase, `add()` then `remove()` them), asserting the final list state is correct against each implementation. `benchmark/benchmark.cpp` measures separate add/remove/contains throughput across thread counts (1/2/4/8) for `FineGrainedListRawMutex`, using large disjoint per-thread key ranges (a low-contention regime only — high-contention/small-key-range benchmarking is deliberately deferred).

```bash
./out/smoke_test   # prints PASS and exits 0 if all assertions hold
./out/benchmark     # prints throughput numbers per thread count
```

## Known Limitations / Scope Notes

**Nodes are intentionally never freed.** This project does not call `delete` anywhere, on purpose, for now. Concurrent removal of nodes without safe memory reclamation (hazard pointers, epoch-based reclamation, etc.) is a hard problem in its own right — a thread can be traversing a node another thread is about to free. Rather than solving that up front, this project deliberately leaks memory in its early stages so it can focus on measuring time-based concurrency metrics (throughput, latency under contention) without also debugging reclamation correctness at the same time.

This is a **temporary, explicit tradeoff**, not an oversight. Safe memory reclamation is planned as future work once more locking algorithms/variants are implemented and measured.

## Status

- `FineGrainedListRawMutex` implements `add`, `remove`, and `contains`, verified under concurrent load by `test/smoke_test.cpp`, and benchmarked for throughput by `benchmark/benchmark.cpp`.
- `LockFreeList` implements `add`, `remove`, and `contains` using CAS, verified under concurrent load by `test/smoke_test.cpp`. Not yet included in the benchmark.
- A `UniqueLock`-based (RAII) sibling of `FineGrainedListRawMutex` is planned next, to compare directly against the raw-mutex version.
- Extending `benchmark/benchmark.cpp` to also cover `LockFreeList`, for a direct lock-based vs. lock-free throughput comparison, is planned.
- No license is set.

## Reference

This project is inspired by the algorithms described in the accompanying paper included in this repo: `some big paper about concurrent linked list.pdf`.
