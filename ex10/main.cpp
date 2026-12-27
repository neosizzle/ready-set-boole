#include <cstdio>
#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>
#include <vector>
#include <algorithm>
#include "main.hpp"

struct TestCase {
    const char *name;
    uint16_t    x;
    uint16_t    y;
    uint32_t    z;   /* expected Z-order index (bits of x and y interleaved) */
};

int main(void)
{
    const uint16_t M = 65535;
    const double   EPS = 1e-6;

    /* x goes in the even bits, y in the odd bits:
     * z = ... y1 x1 y0 x0 */
    TestCase test_cases[] = {
        {"origin",            0, 0, 0x00000000},
        {"x = 1",             1, 0, 0x00000001},
        {"y = 1",             0, 1, 0x00000002},
        {"x = 1, y = 1",      1, 1, 0x00000003},
        {"x = 2",             2, 0, 0x00000004},
        {"y = 2",             0, 2, 0x00000008},
        {"x = 3, y = 3",      3, 3, 0x0000000F},
        {"x = 5, y = 10",     5, 10, 0x000000CC},
        {"x max",             M, 0, 0x55555555},
        {"y max",             0, M, 0xAAAAAAAA},
        {"both max",          M, M, 0xFFFFFFFF},
        {"high bit of x",     0x8000, 0, 0x40000000},
        {"high bit of y",     0, 0x8000, 0x80000000},
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    int passed    = 0;

    for (int i = 0; i < num_tests; i++)
    {
        const TestCase &tc = test_cases[i];
        double result   = map(tc.x, tc.y);
        double expected = (double)tc.z / 4294967295.0;   /* scale to [0, 1] */

        printf("\nTest Case %d: %s (x = %u, y = %u)\n", i + 1, tc.name, tc.x, tc.y);
        printf("Result:   %.9f\n", result);
        printf("Expected: %.9f\n", expected);

        if (result >= 0.0 && result <= 1.0 && std::fabs(result - expected) < EPS)
        {
            passed++;
            printf("\033[32mPASS\033[0m\n");
        }
        else
        {
            printf("\033[31mFAIL\033[0m\n");
        }
    }

    /* Collision test: every (x, y) in a 256 x 256 grid must map to a
     * different value. A float can't keep all 2^32 inputs apart (it has
     * too few distinct values near 1.0), so only the low corner is checked. */
    {
        const int N = 256;
        std::vector<float> values;
        for (int x = 0; x < N; x++)
            for (int y = 0; y < N; y++)
                values.push_back(map(x, y));
        std::sort(values.begin(), values.end());

        int collisions = 0;
        for (size_t i = 1; i < values.size(); i++)
            if (values[i] == values[i - 1])
                collisions++;

        num_tests++;
        printf("\nTest Case %d: no collisions in %d x %d grid\n", num_tests, N, N);
        printf("Collisions: %d\n", collisions);
        if (collisions == 0)
        {
            passed++;
            printf("\033[32mPASS\033[0m\n");
        }
        else
        {
            printf("\033[31mFAIL\033[0m\n");
        }
    }

    /* Spatial locality: walking a 16x16 grid in curve order, every run of
     * s*s points must stay inside one aligned s x s block (s = 2, 4, 8). */
    {
        num_tests++;
        std::vector<std::pair<float, std::pair<int, int> > > pts;
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 16; x++)
                pts.push_back(std::make_pair(map(x, y), std::make_pair(x, y)));
        std::sort(pts.begin(), pts.end());

        bool ok = true;
        for (int s = 2; s <= 8 && ok; s *= 2)
        {
            for (size_t i = 0; i < pts.size() && ok; i++)
            {
                size_t first = i - i % (s * s);   /* start of this run */
                if (pts[i].second.first  / s != pts[first].second.first  / s ||
                    pts[i].second.second / s != pts[first].second.second / s)
                {
                    printf("\n(%d, %d) left its %dx%d block\n",
                           pts[i].second.first, pts[i].second.second, s, s);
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