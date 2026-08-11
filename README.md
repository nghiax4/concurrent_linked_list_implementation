# concurrent-linked-list

Java implementations of concurrent linked-list-based sets, built as a learning/portfolio project. Currently scaffolds a fine-grained (hand-over-hand) locking implementation; the package layout leaves room for additional algorithms (optimistic, lazy, lock-free, etc.) to be added as siblings later.

## API

`concurrentlist.IntSet` is the shared contract that every algorithm implements — a set of primitive ints with:

- `add(int v)`
- `remove(int v)`
- `contains(int v)`

`concurrentlist.algorithms.FineGrainedList` is the current (in-progress) implementation. It is presently a skeleton — its methods throw `UnsupportedOperationException` until the locking protocol is designed and implemented.

## Building and Running

No build tool (Maven/Gradle) is used — just plain `javac` via shell scripts. These scripts are written for bash (WSL Ubuntu):

```bash
./build.sh   # compiles everything under src/ into out/
./run.sh <fully.qualified.MainClass>   # runs a compiled class from out/
```

There is no runnable entry point yet, so `run.sh` is a placeholder until one exists.

## Status

- Testing and benchmarking are deferred (no framework chosen yet; see `test/` and `benchmark/` placeholders).
- No license is set.

## Reference

This project is inspired by the algorithms described in the accompanying paper included in this repo: `some big paper about concurrent linked list.pdf`.
