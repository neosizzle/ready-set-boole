// ./build/main_bench --benchmark_format=json > bench.json
#include <benchmark/benchmark.h>
#include "main.hpp"

#include <cstdio>
#include <string>
#include <unistd.h>

// Generate a valid postfix expression with n operands.
static std::string generate_formula(size_t n) {
    std::string formula;
    formula.reserve(2 * n - 1);

    for (size_t i = 0; i < n; ++i) {
        char operand = (i % 52 < 26)
            ? ('A' + (i % 26))
            : ('a' + (i % 26));

        formula += operand;
    }

    for (size_t i = 1; i < n; ++i) {
        formula += '&';
    }

    return formula;
}

static void BM_Sat(benchmark::State& state) {
    size_t n = static_cast<size_t>(state.range(0));

    std::string formula = generate_formula(n);

    // Save original stdout
    fflush(stdout);
    int original_stdout = dup(STDOUT_FILENO);

    // Redirect stdout to /dev/null
    FILE* dev_null = fopen("/dev/null", "w");
    dup2(fileno(dev_null), STDOUT_FILENO);

    for (auto _ : state) {
        benchmark::DoNotOptimize(sat((char *)formula.c_str()));
    }

    // Restore stdout
    fflush(stdout);
    dup2(original_stdout, STDOUT_FILENO);

    close(original_stdout);
    fclose(dev_null);

    state.SetBytesProcessed(
        state.iterations() * formula.size()
    );
}

BENCHMARK(BM_Sat)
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
    ->Arg(18);
    // ->Arg(20)
    // ->Arg(22)
    // ->Arg(24)
    // ->Arg(26)
    // ->Arg(28)
    // ->Arg(30)
    // ->Arg(32)
    // ->Arg(34)
    // ->Arg(36)
    // ->Arg(38)
    // ->Arg(40);

BENCHMARK_MAIN();