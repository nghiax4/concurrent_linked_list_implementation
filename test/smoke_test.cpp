#include "concurrentlist/algorithms/FineGrainedListRawMutex.hpp"

#include <cassert>
#include <cstdio>
#include <thread>
#include <vector>

constexpr int kNumThreads = 8;
constexpr int kValuesPerThread = 1000;


void testConcurrentAdd() {
    FineGrainedListRawMutex list;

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

    std::printf("testConcurrentAdd passed (%d values across %d threads)\n", total, kNumThreads);
}

void testConcurrentAddThenRemove() {
    FineGrainedListRawMutex list;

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

    std::printf("testConcurrentAddThenRemove passed (%d values across %d threads)\n", total, kNumThreads);
}

int main() {
    testConcurrentAdd();
    testConcurrentAddThenRemove();
    std::printf("PASS\n");
    return 0;
}
