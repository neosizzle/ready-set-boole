// ./build/main_bench --benchmark_format=json > bench.json

#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdint>

// Benchmark adder()
static void BM_Multiplier(benchmark::State& state) {
    uint32_t a = static_cast<uint32_t>(state.range(0));
    uint32_t b = static_cast<uint32_t>(state.range(1));

    for (auto _ : state) {
        // uint32_t result = multiplier(a, b);
        benchmark::DoNotOptimize(multiplier(a, b));
    }
}

// Register benchmarks with different input values
BENCHMARK(BM_Multiplier)
    ->Args({10, 20})
    ->Args({20, 40})
    ->Args({50, 100})
    ->Args({100, 200})
    ->Args({200, 400})
    ->Args({500, 1000})
    ->Args({1000, 2000})
    ->Args({2000, 4000})
    ->Args({5000, 10000})
    ->Args({10000, 20000})
    ->Args({20000, 40000})
    ->Args({50000, 100000})
    ->Args({100000, 200000})
    ->Args({200000, 400000})
    ->Args({500000, 1000000})
    ->Args({1000000, 2000000});

BENCHMARK_MAIN();