// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdint>
#include <random>
#include <utility>
#include <vector>

// Generate n random codes in [0, 1], made the same way map() makes them:
// a random 32-bit Z-order index divided by UINT32_MAX.
// A fixed seed keeps runs comparable.
static std::vector<double> generate_input(size_t n) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<uint32_t> dist(0, UINT32_MAX);
    std::vector<double> codes(n);

    for (size_t i = 0; i < codes.size(); ++i) {
        codes[i] = (double)dist(rng) / (double)UINT32_MAX;
    }

    return codes;
}

static void BM_InverseMap(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::vector<double> codes = generate_input(n);

    for (auto _ : state) {
        for (size_t i = 0; i < n; ++i) {
            std::pair<uint16_t, uint16_t> p = inverse_map(codes[i]);
            benchmark::DoNotOptimize(p);
        }
    }

    // One "item" is one call to inverse_map.
    state.SetItemsProcessed(
        state.iterations() * static_cast<int64_t>(n)
    );

    // Total bytes of input codes read per call (one double).
    state.SetBytesProcessed(
        state.iterations() * static_cast<int64_t>(n) * int64_t(sizeof(double))
    );

    state.SetComplexityN(state.range(0));
}

// N is the number of codes decoded per iteration.
BENCHMARK(BM_InverseMap)
    ->Arg(1 << 1)
    ->Arg(1 << 2)
    ->Arg(1 << 3)
    ->Arg(1 << 4)
    ->Arg(1 << 5)
    ->Arg(1 << 6)
    ->Arg(1 << 7);

BENCHMARK_MAIN();