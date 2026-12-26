#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>
#include "main.hpp"

typedef std::vector<int>              Set;
typedef std::vector<std::vector<int>> PowerSet;

struct TestCase {
    const char *name;
    Set         input;
    PowerSet    expected;
};

static PowerSet normalize(PowerSet ps)
{
    for (size_t i = 0; i < ps.size(); i++)
        std::sort(ps[i].begin(), ps[i].end());
    std::sort(ps.begin(), ps.end(), [](const Set &a, const Set &b) {
        if (a.size() != b.size())
            return a.size() < b.size();
        return a < b;
    });
    return ps;
}

static std::string set_to_str(const Set &s)
{
    std::string out = "{";
    for (size_t i = 0; i < s.size(); i++)
    {
        if (i) out += ", ";
        out += std::to_string(s[i]);
    }
    return out + "}";
}

static std::string ps_to_str(const PowerSet &ps)
{
    std::string out = "{";
    for (size_t i = 0; i < ps.size(); i++)
    {
        if (i) out += ", ";
        out += set_to_str(ps[i]);
    }
    return out + "}";
}

/* Property checks for inputs too large to list by hand:
 * - exactly 2^n subsets
 * - no duplicate subsets
 * - every subset only contains elements from the input, without repeats */
static bool check_properties(const Set &input, const PowerSet &result, std::string &why)
{
    size_t n = input.size();
    if (result.size() != (size_t(1) << n))
    {
        why = "expected " + std::to_string(size_t(1) << n) +
              " subsets, got " + std::to_string(result.size());
        return false;
    }
    PowerSet norm = normalize(result);
    for (size_t i = 1; i < norm.size(); i++)
    {
        if (norm[i] == norm[i - 1])
        {
            why = "duplicate subset " + set_to_str(norm[i]);
            return false;
        }
    }
    Set sorted_input = input;
    std::sort(sorted_input.begin(), sorted_input.end());
    for (size_t i = 0; i < norm.size(); i++)
    {
        if (!std::includes(sorted_input.begin(), sorted_input.end(),
                           norm[i].begin(), norm[i].end()))
        {
            why = "subset " + set_to_str(norm[i]) + " is not part of the input";
            return false;
        }
    }
    return true;
}

int main(void)
{
    TestCase test_cases[] = {
        /* Empty set */
        {"empty set", {}, {{}}},

        /* Single element */
        {"single element", {1}, {{}, {1}}},
        {"single zero", {0}, {{}, {0}}},
        {"single negative", {-5}, {{}, {-5}}},

        /* Two elements */
        {"two elements", {1, 2}, {{}, {1}, {2}, {1, 2}}},
        {"two elements reversed", {2, 1}, {{}, {1}, {2}, {1, 2}}},
        {"zero and positive", {0, 7}, {{}, {0}, {7}, {0, 7}}},

        /* Three elements */
        {"three elements", {1, 2, 3},
            {{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}}},
        {"three unsorted", {3, 1, 2},
            {{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}}},

        /* Negative numbers */
        {"negatives", {-1, -2},
            {{}, {-1}, {-2}, {-1, -2}}},
        {"mixed signs", {-1, 0, 1},
            {{}, {-1}, {0}, {1}, {-1, 0}, {-1, 1}, {0, 1}, {-1, 0, 1}}},

        /* Large values */
        {"int limits", {2147483647, -2147483647 - 1},
            {{}, {2147483647}, {-2147483647 - 1}, {2147483647, -2147483647 - 1}}},

        /* Four elements */
        {"four elements", {1, 2, 3, 4},
            {{}, {1}, {2}, {3}, {4},
             {1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4},
             {1, 2, 3}, {1, 2, 4}, {1, 3, 4}, {2, 3, 4},
             {1, 2, 3, 4}}},
    };

    /* Larger inputs: checked by property instead of a full expected list */
    Set property_cases[] = {
        {1, 2, 3, 4, 5},
        {10, 20, 30, 40, 50, 60},
        {-3, -2, -1, 0, 1, 2, 3},
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
    };

    int num_exact    = sizeof(test_cases) / sizeof(test_cases[0]);
    int num_property = sizeof(property_cases) / sizeof(property_cases[0]);
    int num_tests    = num_exact + num_property;
    int passed       = 0;

    for (int i = 0; i < num_exact; i++)
    {
        PowerSet result   = normalize(powerset(test_cases[i].input));
        PowerSet expected = normalize(test_cases[i].expected);

        printf("\nTest Case %d: %s %s\n", i + 1, test_cases[i].name,
               set_to_str(test_cases[i].input).c_str());
        printf("Result:   %s\n", ps_to_str(result).c_str());
        printf("Expected: %s\n", ps_to_str(expected).c_str());

        if (result == expected)
        {
            passed++;
            printf("\033[32mPASS\033[0m\n");
        }
        else
        {
            printf("\033[31mFAIL\033[0m\n");
        }
    }

    for (int i = 0; i < num_property; i++)
    {
        const Set &input = property_cases[i];
        PowerSet result  = powerset(input);
        std::string why;

        printf("\nTest Case %d: properties of %s\n", num_exact + i + 1,
               set_to_str(input).c_str());
        printf("Subsets:  %zu (expected %zu)\n", result.size(),
               size_t(1) << input.size());

        if (check_properties(input, result, why))
        {
            passed++;
            printf("\033[32mPASS\033[0m\n");
        }
        else
        {
            printf("Reason:   %s\n", why.c_str());
            printf("\033[31mFAIL\033[0m\n");
        }
    }

    printf("\n%d/%d tests passed\n", passed, num_tests);

    return passed == num_tests ? 0 : 1;
}