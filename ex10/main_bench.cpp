// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdint>
#include <random>
#include <vector>

// Generate n random (x, y) points across the full uint16_t range.
// A fixed seed keeps runs comparable.
static std::vector<uint16_t> generate_input(size_t n) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 65535);
    std::vector<uint16_t> coords(n * 2);

    for (size_t i = 0; i < coords.size(); ++i) {
        coords[i] = static_cast<uint16_t>(dist(rng));
    }

    return coords;
}

static void BM_Map(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::vector<uint16_t> coords = generate_input(n);

    for (auto _ : state) {
        for (size_t i = 0; i < n; ++i) {
            float z = map(coords[2 * i], coords[2 * i + 1]);
            benchmark::DoNotOptimize(z);
        }
    }

    // One "item" is one call to map.
    state.SetItemsProcessed(
        state.iterations() * static_cast<int64_t>(n)
    );

    // Total bytes of input coordinates read per call (x and y).
    state.SetBytesProcessed(
        state.iterations() * static_cast<int64_t>(n) * int64_t(2 * sizeof(uint16_t))
    );

    state.SetComplexityN(state.range(0));
}

// N is the number of points mapped per iteration.
BENCHMARK(BM_Map)
    ->Arg(1 << 1)
    ->Arg(1 << 2)
    ->Arg(1 << 3)
    ->Arg(1 << 4)
    ->Arg(1 << 5)
    ->Arg(1 << 6)
    ->Arg(1 << 7);

BENCHMARK_MAIN();