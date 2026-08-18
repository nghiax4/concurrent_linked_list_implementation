# concurrent-linked-list

C++ implementations of concurrent linked-list-based sets, built as a learning/portfolio project. Currently scaffolding a fine-grained (hand-over-hand) locking implementation; the directory layout leaves room for additional algorithms (coarse-grained, optimistic, lazy, lock-free, etc.) to be added as siblings later.

## API

`concurrentlist::IntSet` (`include/concurrentlist/IntSet.hpp`) is the shared abstract base class that every algorithm implements — a set of primitive ints with:

- `add(int v)`
- `remove(int v)`
- `contains(int v)`

`concurrentlist::algorithms::FineGrainedList` (`include/concurrentlist/algorithms/FineGrainedList.hpp`) is the current (in-progress) implementation. It is presently a skeleton — the class shape is declared but the node structure, locking, and method bodies are not yet designed/implemented.

## Building and Running

No build system (CMake, Make) is used — just plain `g++` via a shell script. This is written for bash (WSL Ubuntu):

```bash
./build.sh   # compiles everything under src/ (with headers from include/) into out/
```

This produces `out/concurrent_linked_list`. There is no meaningful runtime behavior yet — `src/main.cpp` is an empty entry point until the algorithm and any benchmark/test driver are written.

## Known Limitations / Scope Notes

**Nodes are intentionally never freed.** This project does not call `delete` anywhere, on purpose, for now. Once fine-grained locking is implemented, concurrent removal of nodes without safe memory reclamation (hazard pointers, epoch-based reclamation, etc.) is a hard problem in its own right — a thread can be traversing a node another thread is about to free. Rather than solving that up front, this project deliberately leaks memory in its early stages so it can focus on measuring time-based concurrency metrics (throughput, latency under contention) without also debugging reclamation correctness at the same time.

This is a **temporary, explicit tradeoff**, not an oversight. Safe memory reclamation is planned as future work once the locking algorithms themselves are implemented and measured.

## Status

- Testing and benchmarking are deferred (no framework chosen yet; see `test/` and `benchmark/` placeholders).
- No license is set.

## Reference

This project is inspired by the algorithms described in the accompanying paper included in this repo: `some big paper about concurrent linked list.pdf`.
