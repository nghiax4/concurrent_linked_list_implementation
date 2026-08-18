# concurrent-linked-list

C++ implementations of concurrent linked-list-based sets, built as a learning/portfolio project. Currently implements fine-grained (hand-over-hand) locking; the directory layout leaves room for additional algorithms (coarse-grained, optimistic, lazy, lock-free, etc.), and additional locking-mechanism variants of the same algorithm, to be added as siblings later.

## API

`IntSet` (`include/concurrentlist/IntSet.hpp`) is the shared abstract base class that every algorithm implements — a set of primitive ints with:

- `add(int v)`
- `remove(int v)`
- `contains(int v)`

`FineGrainedListRawMutex` (`include/concurrentlist/algorithms/FineGrainedListRawMutex.hpp`) is the current implementation: a sorted singly-linked list with sentinel head/tail nodes, using hand-over-hand lock coupling (lock the next node before releasing the current one) so threads working on different parts of the list don't block each other. It uses raw `std::mutex` `lock()`/`unlock()` calls (no RAII wrapper) — a `UniqueLock`-based sibling using RAII locking is planned to compare against it directly.

## Building and Running

No build system (CMake, Make) is used — just plain Python scripts that shell out to `g++`. Written for WSL Ubuntu (use `python3`; on some Windows shells the plain `python` command may be needed instead if `python3` resolves to a broken Microsoft Store stub):

```bash
python3 build.py   # compiles everything under src/ (with headers from include/) into out/concurrent_linked_list
python3 test.py    # compiles test/smoke_test.cpp + library sources (excluding main.cpp) into out/smoke_test
```

`src/main.cpp` is currently just an empty entry point — there is no benchmark driver yet (see `benchmark/`). `test/smoke_test.cpp` is a multithreaded smoke test: several threads concurrently `add()` disjoint ranges of values (and, in a second phase, `add()` then `remove()` them), asserting the final list state is correct. Run it directly after building:

```bash
./out/smoke_test   # prints PASS and exits 0 if all assertions hold
```

## Known Limitations / Scope Notes

**Nodes are intentionally never freed.** This project does not call `delete` anywhere, on purpose, for now. Concurrent removal of nodes without safe memory reclamation (hazard pointers, epoch-based reclamation, etc.) is a hard problem in its own right — a thread can be traversing a node another thread is about to free. Rather than solving that up front, this project deliberately leaks memory in its early stages so it can focus on measuring time-based concurrency metrics (throughput, latency under contention) without also debugging reclamation correctness at the same time.

This is a **temporary, explicit tradeoff**, not an oversight. Safe memory reclamation is planned as future work once more locking algorithms/variants are implemented and measured.

## Status

- `FineGrainedListRawMutex` implements `add`, `remove`, and `contains`, verified under concurrent load by `test/smoke_test.cpp`.
- A `UniqueLock`-based (RAII) sibling implementation is planned next, to compare directly against the raw-mutex version.
- Benchmarking is deferred (see `benchmark/` placeholder) — planned as simple hand-rolled timing, not a framework like Google Benchmark.
- No license is set.

## Reference

This project is inspired by the algorithms described in the accompanying paper included in this repo: `some big paper about concurrent linked list.pdf`.
