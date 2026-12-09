
// ./build/main_bench --benchmark_format=json > bench.json

#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdint>

static void BM_GrayCode(benchmark::State& state) {
    uint32_t a = static_cast<uint32_t>(state.range(0));

    for (auto _ : state) {
        benchmark::DoNotOptimize(gray_code(a));
    }
}

// Register benchmarks with different input values
BENCHMARK(BM_GrayCode)
    ->Arg(10)
    ->Arg(20)
    ->Arg(50)
    ->Arg(100)
    ->Arg(200)
    ->Arg(500)
    ->Arg(1000)
    ->Arg(2000)
    ->Arg(5000)
    ->Arg(10000)
    ->Arg(20000)
    ->Arg(50000)
    ->Arg(100000)
    ->Arg(200000)
    ->Arg(500000)
    ->Arg(1000000);

BENCHMARK_MAIN();
