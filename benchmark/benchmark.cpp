// Throughput benchmark for FineGrainedListRawMutex.
//
// Three separate workloads (pure add, pure remove, pure contains) are each
// timed across a sweep of thread counts (1/2/4/8). Every workload uses a
// large, disjoint key range per thread — low lock contention, since threads
// mostly touch different parts of the list. This measures "how well does
// the algorithm scale when threads aren't fighting over the same nodes,"
// NOT worst-case contention behavior (that's a separate, harder experiment
// with a small shared key range, deliberately left for later).

#include "concurrentlist/algorithms/FineGrainedListRawMutex.hpp"
#include "concurrentlist/algorithms/LockFreeList.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <functional>
#include <random>
#include <thread>
#include <vector>

constexpr int kThreadCounts[] = {1, 2, 4, 8};
constexpr int kOpsPerThread = 500;

// Every benchmark run gives each thread its own disjoint slice of this
// range to operate on, so threads never contend for the same nodes.
constexpr int kKeySpacePerThread = 1000000;

// Runs work() concurrently across numThreads threads, timing only the
// concurrent portion (thread creation/join overhead is excluded from the
// timed region as much as std::thread allows). Returns ops/sec.
//
// work(threadIndex) is called once per thread and is responsible for
// performing all of that thread's operations itself (so the loop count
// lives inside work, not here — different workloads may want to loop
// differently).
template <typename Work>
double runTimed(int numThreads, Work work) {
    std::vector<std::thread> threads;
    threads.reserve(numThreads);

    auto start = std::chrono::steady_clock::now();

    for (int t = 0; t < numThreads; ++t) {
        threads.emplace_back(work, t);
    }
    for (auto &th : threads) {
        th.join();
    }

    auto end = std::chrono::steady_clock::now();
    double seconds = std::chrono::duration<double>(end - start).count();

    double totalOps = static_cast<double>(numThreads) * kOpsPerThread;
    return totalOps / seconds;
}

double benchmarkAdd(IntSet &list, int numThreads) {
    return runTimed(numThreads, [&list](int t) {
        int base = t * kKeySpacePerThread;
        for (int i = 0; i < kOpsPerThread; ++i) {
            list.add(base + i);
        }
    });
}

double benchmarkRemove(IntSet &list, int numThreads) {
    // Pre-populate (untimed) so remove() has real nodes to find and unlink,
    // not just an empty list it walks straight through to the tail sentinel.
    for (int t = 0; t < numThreads; ++t) {
        int base = t * kKeySpacePerThread;
        for (int i = 0; i < kOpsPerThread; ++i) {
            list.add(base + i);
        }
    }

    // Precompute a shuffled removal order per thread. Removing in ascending
    // order would make each removal target the new frontmost node in that
    // thread's range, shrinking the walk distance every iteration — that
    // would make this benchmark's number incomparable to add/contains,
    // which don't have that shrinking-distance effect. Shuffling makes the
    // average walk distance representative instead.
    std::vector<std::vector<int>> removalOrders(numThreads);
    std::mt19937 rng(42);
    for (int t = 0; t < numThreads; ++t) {
        int base = t * kKeySpacePerThread;
        removalOrders[t].resize(kOpsPerThread);
        for (int i = 0; i < kOpsPerThread; ++i) {
            removalOrders[t][i] = base + i;
        }
        std::shuffle(removalOrders[t].begin(), removalOrders[t].end(), rng);
    }

    return runTimed(numThreads, [&list, &removalOrders](int t) {
        for (int value : removalOrders[t]) {
            list.remove(value);
        }
    });
}

double benchmarkContains(IntSet &list, int numThreads) {
    // Pre-populate (untimed) so contains() actually walks through real
    // nodes on its way to a hit, instead of measuring an empty-list no-op.
    for (int t = 0; t < numThreads; ++t) {
        int base = t * kKeySpacePerThread;
        for (int i = 0; i < kOpsPerThread; ++i) {
            list.add(base + i);
        }
    }

    return runTimed(numThreads, [&list](int t) {
        int base = t * kKeySpacePerThread;
        for (int i = 0; i < kOpsPerThread; ++i) {
            list.contains(base + i);
        }
    });
}

void runSweep(const char *label, std::function<std::unique_ptr<IntSet>()> makeList) {
    std::printf("%s throughput (ops/sec), %d ops/thread, disjoint key ranges\n\n", label, kOpsPerThread);
    std::printf("%-8s %15s %15s %15s\n", "threads", "add", "remove", "contains");

    for (int numThreads : kThreadCounts) {
        auto addList = makeList();
        double addRate = benchmarkAdd(*addList, numThreads);

        auto removeList = makeList();
        double removeRate = benchmarkRemove(*removeList, numThreads);

        auto containsList = makeList();
        double containsRate = benchmarkContains(*containsList, numThreads);

        std::printf("%-8d %15.0f %15.0f %15.0f\n", numThreads, addRate, removeRate, containsRate);
    }
}

int main() {
    runSweep("FineGrainedListRawMutex", []() -> std::unique_ptr<IntSet> {
        return std::make_unique<FineGrainedListRawMutex>();
    });

    std::printf("\n");

    runSweep("LockFreeList", []() -> std::unique_ptr<IntSet> {
        return std::make_unique<LockFreeList>();
    });

    return 0;
}
