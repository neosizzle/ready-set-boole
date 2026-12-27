// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdio>
#include <random>
#include <vector>
#include <unistd.h>

// Generate 6 sets drawn from the range {0, 1, ..., n - 1}.
// Each value goes into each set with probability 1/2, so the sets
// overlap partially and every operator has real work to do.
// A fixed seed keeps runs comparable.
static std::vector<std::vector<int>> generate_input(size_t n) {
    std::mt19937 rng(42);
    std::bernoulli_distribution coin(0.5);
    std::vector<std::vector<int>> sets(6);

    for (size_t s = 0; s < sets.size(); ++s) {
        sets[s].reserve(n / 2 + 1);
        for (size_t v = 0; v < n; ++v) {
            if (coin(rng)) {
                sets[s].push_back(static_cast<int>(v));
            }
        }
    }

    return sets;
}

static void BM_EvalSet(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::vector<std::vector<int>> input = generate_input(n);

    // Uses every set and every operator.
    const char* formula = "AB&C|D^E>F=!";

    int64_t elements = 0;
    for (size_t i = 0; i < input.size(); ++i) {
        elements += static_cast<int64_t>(input[i].size());
    }

    // Save original stdout
    fflush(stdout);
    int original_stdout = dup(STDOUT_FILENO);

    // Redirect stdout to /dev/null
    FILE* dev_null = fopen("/dev/null", "w");
    dup2(fileno(dev_null), STDOUT_FILENO);

    for (auto _ : state) {
        // eval_set takes its sets by value, so the copy of `input`
        // is part of every measured call.
        std::vector<int> result = eval_set(formula, input);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }

    // Restore stdout
    fflush(stdout);
    dup2(original_stdout, STDOUT_FILENO);

    close(original_stdout);
    fclose(dev_null);

    // One "item" is one input element across all sets.
    state.SetItemsProcessed(
        state.iterations() * elements
    );

    // Total bytes of input ints read per call.
    state.SetBytesProcessed(
        state.iterations() * elements * int64_t(sizeof(int))
    );

    state.SetComplexityN(state.range(0));
}

// N is the size of the value range each set is drawn from.
BENCHMARK(BM_EvalSet)
    ->Arg(1 << 1)
    ->Arg(1 << 2)
    ->Arg(1 << 3)
    ->Arg(1 << 4)
    ->Arg(1 << 5)
    ->Arg(1 << 6)
    ->Arg(1 << 7)
    ->Arg(1 << 8)
    ->Arg(1 << 9);

BENCHMARK_MAIN();