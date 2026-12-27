#include <cstdio>
#include <cstdint>
#include <cmath>
#include <utility>
#include "main.hpp"

struct TestCase {
    const char *name;
    uint32_t    z;   /* Z-order index (bits of x and y interleaved) */
    uint16_t    x;   /* expected x */
    uint16_t    y;   /* expected y */
};

/* Same scaling as map(): z / UINT32_MAX, done in float. */
static double code_of(uint32_t z)
{
    return (double)z / (double)UINT32_MAX;
}

int main(void)
{
    const uint16_t M = 65535;
    const double   EPS = 1e-6;

    /* x is in the even bits, y in the odd bits:
     * z = ... y1 x1 y0 x0 */
    TestCase test_cases[] = {
        {"origin",            0x00000000, 0, 0},
        {"x = 1",             0x00000001, 1, 0},
        {"y = 1",             0x00000002, 0, 1},
        {"x = 1, y = 1",      0x00000003, 1, 1},
        {"x = 2",             0x00000004, 2, 0},
        {"y = 2",             0x00000008, 0, 2},
        {"x = 3, y = 3",      0x0000000F, 3, 3},
        {"x = 5, y = 10",     0x00000099, 5, 10},
        {"x max",             0x55555555, M, 0},
        {"y max",             0xAAAAAAAA, 0, M},
        {"both max",          0xFFFFFFFF, M, M},
        {"high bit of x",     0x40000000, 0x8000, 0},
        {"high bit of y",     0x80000000, 0, 0x8000},
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    int passed    = 0;

    for (int i = 0; i < num_tests; i++)
    {
        const TestCase &tc = test_cases[i];
        double code = code_of(tc.z);
        std::pair<uint16_t, uint16_t> r = inverse_map(code);

        printf("\nTest Case %d: %s (z = 0x%08X, code = %.9f)\n", i + 1, tc.name, tc.z, code);
        printf("Result:   (%u, %u)\n", r.first, r.second);

        bool ok;
        if (tc.z < (1u << 24))
        {
            /* A float holds every integer below 2^24 exactly, so x and y
             * must come back exactly. */
            printf("Expected: (%u, %u)\n", tc.x, tc.y);
            ok = r.first == tc.x && r.second == tc.y;
        }
        else
        {
            /* Above 2^24 the float has already dropped the low bits of z,
             * so x and y can't be recovered exactly. Check instead that the
             * point found maps back to the same float. */
            double back = map(r.first, r.second);
            printf("Expected: about (%u, %u); map(result) must equal code\n", tc.x, tc.y);
            printf("map(result) = %.9f\n", back);
            ok = std::fabs(back - code) < EPS;
        }

        if (ok) { passed++; printf("\033[32mPASS\033[0m\n"); }
        else    { printf("\033[31mFAIL\033[0m\n"); }
    }

    /* Round trip: inverse_map(map(x, y)) must give back (x, y) for every
     * point in a 256 x 256 grid. (Exact up to 4096 x 4096, where z still
     * fits in a float's 24 bits; the low corner keeps the test fast.) */
    {
        const int N = 256;
        int mismatches = 0;
        for (int x = 0; x < N; x++)
            for (int y = 0; y < N; y++)
            {
                std::pair<uint16_t, uint16_t> r = inverse_map(map(x, y));
                if (r.first != x || r.second != y)
                {
                    if (mismatches == 0)
                        printf("\n(%d, %d) came back as (%u, %u)\n", x, y, r.first, r.second);
                    mismatches++;
                }
            }

        num_tests++;
        printf("\nTest Case %d: round trip in %d x %d grid\n", num_tests, N, N);
        printf("Mismatches: %d\n", mismatches);
        if (mismatches == 0) { passed++; printf("\033[32mPASS\033[0m\n"); }
        else                 { printf("\033[31mFAIL\033[0m\n"); }
    }

    /* Spatial locality: decoding the codes 0..255 in order walks a 16x16
     * grid, and every run of s*s codes must stay inside one aligned
     * s x s block (s = 2, 4, 8). */
    {
        num_tests++;
        bool ok = true;
        for (uint32_t s = 2; s <= 8 && ok; s *= 2)
        {
            for (uint32_t z = 0; z < 256 && ok; z++)
            {
                uint32_t first = z - z % (s * s);   /* start of this run */
                std::pair<uint16_t, uint16_t> p = inverse_map(code_of(z));
                std::pair<uint16_t, uint16_t> f = inverse_map(code_of(first));
                if (p.first / s != f.first / s || p.second / s != f.second / s)
                {
                    printf("\ncode %u -> (%u, %u) left its %ux%u block\n",
                           z, p.first, p.second, s, s);
                    ok = false;
                }
            }
        }
        printf("\nTest Case %d: curve order stays inside 2x2, 4x4, 8x8 blocks\n", num_tests);
        if (ok) { passed++; printf("\033[32mPASS\033[0m\n"); }
        else    { printf("\033[31mFAIL\033[0m\n"); }
    }

    printf("\n%d/%d tests passed\n", passed, num_tests);

    return passed == num_tests ? 0 : 1;
}