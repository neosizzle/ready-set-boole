// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdio>
#include <vector>
#include <unistd.h>

// Generate an input set of n distinct integers: {0, 1, ..., n - 1}.
static std::vector<int> generate_input(size_t n) {
    std::vector<int> input;
    input.reserve(n);

    for (size_t i = 0; i < n; ++i) {
        input.push_back(static_cast<int>(i));
    }

    return input;
}

static void BM_Powerset(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::vector<int> input = generate_input(n);

    // Save original stdout
    fflush(stdout);
    int original_stdout = dup(STDOUT_FILENO);

    // Redirect stdout to /dev/null
    FILE* dev_null = fopen("/dev/null", "w");
    dup2(fileno(dev_null), STDOUT_FILENO);

    for (auto _ : state) {
        // powerset takes its argument by value, so the copy of `input`
        // is part of every measured call.
        std::vector<std::vector<int>> result = powerset(input);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }

    // Restore stdout
    fflush(stdout);
    dup2(original_stdout, STDOUT_FILENO);

    close(original_stdout);
    fclose(dev_null);

    // One "item" is one subset produced: 2^n per call.
    state.SetItemsProcessed(
        state.iterations() * (int64_t(1) << n)
    );

    // Total ints written across all subsets: n * 2^(n-1) per call.
    state.SetBytesProcessed(
        state.iterations() * int64_t(n) * (int64_t(1) << n) / 2
            * int64_t(sizeof(int))
    );

    state.SetComplexityN(state.range(0));
}

// Arg(0) is left out: the complexity fit requires N > 0.
BENCHMARK(BM_Powerset)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Arg(4)
    ->Arg(5)
    ->Arg(6)
    ->Arg(7)
    ->Arg(8)
    ->Arg(9)
    ->Arg(10)
    ->Arg(12)
    ->Arg(14)
    ->Arg(16)
    ->Arg(18)
    ->Arg(20);

BENCHMARK_MAIN();