#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>
#include "main.hpp"

typedef std::vector<int>              Set;
typedef std::vector<std::vector<int>> Sets;

struct TestCase {
    const char *name;
    const char *formula;
    Sets        sets;
    Set         expected;
};

struct IdentityCase {
    const char *name;
    const char *lhs;
    const char *rhs;
    Sets        sets;
};

static Set normalize(Set s)
{
    std::sort(s.begin(), s.end());
    return s;
}

static Set universe_of(const Sets &sets)
{
    Set u;
    for (size_t i = 0; i < sets.size(); i++)
        u.insert(u.end(), sets[i].begin(), sets[i].end());
    std::sort(u.begin(), u.end());
    u.erase(std::unique(u.begin(), u.end()), u.end());
    return u;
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

static std::string sets_to_str(const Sets &sets)
{
    std::string out;
    for (size_t i = 0; i < sets.size(); i++)
    {
        if (i) out += ", ";
        out += std::string(1, char('A' + i)) + " = " + set_to_str(sets[i]);
    }
    return out;
}

/* Every result must:
 * - contain no duplicate elements
 * - only contain elements from the universe (union of all sets) */
static bool check_properties(const Sets &sets, const Set &result, std::string &why)
{
    Set norm = normalize(result);
    for (size_t i = 1; i < norm.size(); i++)
    {
        if (norm[i] == norm[i - 1])
        {
            why = "duplicate element " + std::to_string(norm[i]);
            return false;
        }
    }
    Set u = universe_of(sets);
    for (size_t i = 0; i < norm.size(); i++)
    {
        if (!std::binary_search(u.begin(), u.end(), norm[i]))
        {
            why = "element " + std::to_string(norm[i]) + " is not in the universe";
            return false;
        }
    }
    return true;
}

int main(void)
{
    const int IMAX = 2147483647;
    const int IMIN = -2147483647 - 1;

    TestCase test_cases[] = {
        /* Examples from the subject */
        {"subject: intersection", "AB&", {{0, 1, 2}, {0, 3, 4}}, {0}},
        {"subject: union",        "AB|", {{0, 1, 2}, {3, 4, 5}}, {0, 1, 2, 3, 4, 5}},
        {"subject: negation",     "A!",  {{0, 1, 2}},            {}},

        /* Single set */
        {"single variable",       "A",   {{1, 2, 3}},            {1, 2, 3}},
        {"third variable only",   "C",   {{1}, {2}, {3}},        {3}},
        {"negation with universe","A!",  {{0, 1, 2}, {3, 4}},    {3, 4}},
        {"double negation",       "A!!", {{1, 2}, {3}},          {1, 2}},

        /* Each binary operator */
        {"intersection disjoint", "AB&", {{1, 2}, {3, 4}},       {}},
        {"xor (symmetric diff)",  "AB^", {{0, 1, 2}, {1, 2, 3}}, {0, 3}},
        {"material condition",    "AB>", {{0, 1, 2}, {1, 2, 3}}, {1, 2, 3}},
        {"material cond. 3 sets", "AB>", {{1, 2}, {2, 3}, {4}},  {2, 3, 4}},
        {"equivalence 2 sets",    "AB=", {{0, 1, 2}, {1, 2, 3}}, {1, 2}},
        /* C is unused but adds 7 to the universe: 3 is in both, 7 in neither */
        {"equivalence 3 sets",    "AB=", {{1, 2, 3}, {3, 4, 5}, {7}}, {3, 7}},
        {"equivalence disjoint",  "AB=", {{1, 2, 3}, {4, 5, 6}, {7}}, {7}},

        /* Same variable twice */
        {"A and A",               "AA&",  {{1, 2}},              {1, 2}},
        {"contradiction",         "AA!&", {{1, 2}, {3}},         {}},
        {"tautology = universe",  "AA!|", {{1, 2}, {3}},         {1, 2, 3}},

        /* Identical sets */
        {"xor identical",         "AB^", {{1, 2}, {1, 2}},       {}},
        {"equivalence identical", "AB=", {{1, 2}, {1, 2}},       {1, 2}},

        /* Empty sets */
        {"union of empties",      "AB|", {{}, {}},               {}},
        {"negate empty universe", "A!",  {{}},                   {}},
        {"empty with non-empty",  "AB&", {{}, {1, 2}},           {}},
        {"negate empty set",      "A!",  {{}, {1, 2}},           {1, 2}},

        /* Element values and order */
        {"negatives",             "AB&", {{-1, 0, 1}, {-1, 5}},  {-1}},
        {"unsorted input",        "AB|", {{3, 1, 2}, {5, 4}},    {1, 2, 3, 4, 5}},
        {"int limits",            "AB^", {{IMAX, 0}, {IMIN, 0}}, {IMIN, IMAX}},

        /* Longer formulas */
        {"three sets",            "ABC&|", {{1}, {2, 3}, {3, 4}}, {1, 3}},
        {"de morgan result",      "AB|!",  {{1, 2}, {2, 3}, {4}}, {4}},
        {"distributive result",   "ABC|&", {{1, 2, 3}, {2, 4}, {3, 5}}, {2, 3}},
        {"four sets",             "AB&C|D^",
            {{1, 2, 3}, {2, 3, 4}, {5}, {3, 5, 6}}, {2, 6}},
    };

    /* Shared fixture for identities: D is never used in a formula,
     * it only widens the universe so "!" is not trivial. */
    Sets fx = {
        {-5, -3, 0, 2, 4, 8, 13},
        {-3, -1, 0, 1, 4, 9},
        {0, 2, 3, 9, 13, 21},
        {7, 100},
    };

    IdentityCase identity_cases[] = {
        {"equivalence = not xor",     "AB=",   "AB^!",      fx},
        {"material condition",        "AB>",   "A!B|",      fx},
        {"contrapositive",            "AB>",   "B!A!>",     fx},
        {"xor definition",            "AB^",   "AB!&A!B&|", fx},
        {"de morgan (and)",           "AB&!",  "A!B!|",     fx},
        {"de morgan (or)",            "AB|!",  "A!B!&",     fx},
        {"distributive & over |",     "ABC|&", "AB&AC&|",   fx},
        {"distributive | over &",     "ABC&|", "AB|AC|&",   fx},
        {"commutative xor",           "AB^",   "BA^",       fx},
        {"commutative equivalence",   "AB=",   "BA=",       fx},
        {"associative or",            "AB|C|", "ABC||",     fx},
        {"associative and",           "AB&C&", "ABC&&",     fx},
        {"absorption",                "AAB&|", "A",         fx},
        {"double negation",           "A!!",   "A",         fx},
        {"tautology = union of all",  "AA!|",  "ABCD|||",   fx},
        {"contradictions agree",      "AA!&",  "BB!&",      fx},
    };

    int num_exact    = sizeof(test_cases) / sizeof(test_cases[0]);
    int num_identity = sizeof(identity_cases) / sizeof(identity_cases[0]);
    int num_tests    = num_exact + num_identity;
    int passed       = 0;

    for (int i = 0; i < num_exact; i++)
    {
        const TestCase &tc = test_cases[i];
        Set raw      = eval_set(tc.formula, tc.sets);
        Set result   = normalize(raw);
        Set expected = normalize(tc.expected);
        std::string why;

        printf("\nTest Case %d: %s \"%s\"\n", i + 1, tc.name, tc.formula);
        printf("Sets:     %s\n", sets_to_str(tc.sets).c_str());
        printf("Result:   %s\n", set_to_str(result).c_str());
        printf("Expected: %s\n", set_to_str(expected).c_str());

        bool ok = check_properties(tc.sets, raw, why);
        if (ok && result != expected)
        {
            ok  = false;
            why = "result does not match expected";
        }
        if (ok)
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

    for (int i = 0; i < num_identity; i++)
    {
        const IdentityCase &ic = identity_cases[i];
        Set lhs_raw = eval_set(ic.lhs, ic.sets);
        Set rhs_raw = eval_set(ic.rhs, ic.sets);
        Set lhs     = normalize(lhs_raw);
        Set rhs     = normalize(rhs_raw);
        std::string why;

        printf("\nTest Case %d: identity %s: \"%s\" == \"%s\"\n",
               num_exact + i + 1, ic.name, ic.lhs, ic.rhs);
        printf("Sets:     %s\n", sets_to_str(ic.sets).c_str());
        printf("Left:     %s\n", set_to_str(lhs).c_str());
        printf("Right:    %s\n", set_to_str(rhs).c_str());

        bool ok = check_properties(ic.sets, lhs_raw, why) &&
                  check_properties(ic.sets, rhs_raw, why);
        if (ok && lhs != rhs)
        {
            ok  = false;
            why = "the two sides differ";
        }
        if (ok)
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