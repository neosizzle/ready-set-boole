
// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdint>
#include <string>

// Generate a valid postfix expression with n operands.
// Example: n=3 -> "101&&"
static std::string generate_formula(size_t n) {
    std::string formula;
    formula.reserve(2 * n - 1);

    // Push n operands
    for (size_t i = 0; i < n; ++i) {
        formula += (i % 2 == 0) ? '1' : '0';
    }

    // Reduce the stack using AND operators
    for (size_t i = 1; i < n; ++i) {
        formula += '&';
    }

    return formula;
}

static void BM_EvalFormula(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    // Generate input outside the timed benchmark loop
    std::string formula = generate_formula(n);

    for (auto _ : state) {
        auto result = convert_to_bit(eval_formula(formula.c_str()));

        benchmark::DoNotOptimize(result);
    }

    state.SetBytesProcessed(
        state.iterations() * formula.size()
    );
}

// Register benchmarks with increasing input sizes
BENCHMARK(BM_EvalFormula)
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
