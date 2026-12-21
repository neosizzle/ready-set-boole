// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdlib>
#include <cstring>
#include <string>

// Generate a valid postfix expression with n operands.
static std::string generate_formula(size_t n) {
    std::string formula;
    formula.reserve(2 * n - 1);

    for (size_t i = 0; i < n; ++i) {
        formula += (i % 2 == 0) ? '1' : '0';
    }

    for (size_t i = 1; i < n; ++i) {
        formula += '&';
    }

    return formula;
}

static void BM_ConjunctionNormalForm(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::string formula = generate_formula(n);

    for (auto _ : state) {
        char* input = strdup(formula.c_str());
        char* result = conjunction_normal_form(input);

        benchmark::DoNotOptimize(result);
        std::free(result);
    }

    state.SetBytesProcessed(
        state.iterations() * formula.size()
    );
}

BENCHMARK(BM_NegationNormalForm)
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
