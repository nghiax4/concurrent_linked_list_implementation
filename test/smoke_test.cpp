#include "concurrentlist/algorithms/FineGrainedListRawMutex.hpp"
#include "concurrentlist/algorithms/LockFreeList.hpp"

#include <cassert>
#include <cstdio>
#include <thread>
#include <vector>

constexpr int kNumThreads = 8;
constexpr int kValuesPerThread = 1000;


void testConcurrentAdd(IntSet& list, const char* label) {
    std::vector<std::thread> threads;
    for (int t = 0; t < kNumThreads; ++t) {
        threads.emplace_back([&list, t]() {
            int start = t * kValuesPerThread;
            int end = start + kValuesPerThread;
            for (int v = start; v < end; ++v) {
                list.add(v);
            }
        });
    }

    for (auto& th : threads) {
        th.join();
    }

    int total = kNumThreads * kValuesPerThread;
    for (int v = 0; v < total; ++v) {
        assert(list.contains(v));
    }

    // Spot-check just outside the range to make sure nothing leaked past
    // the boundaries
    assert(!list.contains(-1));
    assert(!list.contains(total));

    std::printf("testConcurrentAdd[%s] passed (%d values across %d threads)\n", label, total, kNumThreads);
}

void testConcurrentAddThenRemove(IntSet& list, const char* label) {
    std::vector<std::thread> threads;
    for (int t = 0; t < kNumThreads; ++t) {
        threads.emplace_back([&list, t]() {
            int start = t * kValuesPerThread;
            int end = start + kValuesPerThread;
            for (int v = start; v < end; ++v) {
                list.add(v);
            }
            for (int v = start; v < end; ++v) {
                list.remove(v);
            }
        });
    }

    for (auto& th : threads) {
        th.join();
    }

    int total = kNumThreads * kValuesPerThread;
    for (int v = 0; v < total; ++v) {
        assert(!list.contains(v));
    }

    std::printf("testConcurrentAddThenRemove[%s] passed (%d values across %d threads)\n", label, total, kNumThreads);
}

int main() {
    FineGrainedListRawMutex fgList1;
    testConcurrentAdd(fgList1, "FineGrainedListRawMutex");

    FineGrainedListRawMutex fgList2;
    testConcurrentAddThenRemove(fgList2, "FineGrainedListRawMutex");

    LockFreeList lfList1;
    testConcurrentAdd(lfList1, "LockFreeList");

    LockFreeList lfList2;
    testConcurrentAddThenRemove(lfList2, "LockFreeList");

    std::printf("PASS\n");
    return 0;
}
