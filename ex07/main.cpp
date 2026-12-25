#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.hpp"

struct TestCase {
    const char *input;
    int expected;
};

int main(void)
{
    struct TestCase test_cases[] = {
        /* Simple variables */
        {"A", 1},
        {"B", 1},
        {"Z", 1},

        /* Negation */
        {"A!", 1},
        {"B!", 1},

        /* AND */
        {"AB&", 1},
        {"AA!&", 0},
        {"AB&A!&", 0},

        /* OR */
        {"AB|", 1},
        {"AA!|", 1},
        {"AB|A!&", 1},

        /* Implication: A > B */
        {"AB>", 1},
        {"AA!>", 1},
        {"AA!&", 0},

        /* Equivalence */
        {"AB=", 1},
        {"AA=", 1},
        {"AA!=", 0},

        /* More complex formulas */
        {"AB&CD&|", 1},
        {"AB&AB&!&", 0},
        {"AB|AB!|&", 1},
        {"AB&AB!&|", 1},
        {"AB&AB!&&", 0},

        /* Nested expressions */
        {"ABC&&", 1},
        {"ABC&|", 1},
        {"AB|C&", 1},
        {"AB&C|", 1},

        /* Unsatisfiable expressions */
        {"AA!&", 0},
        {"AA!&BB|&", 0},
        {"AB&A!|B!&", 1},

        /* Satisfiable tautologies and other expressions */
        {"AA!|", 1},
        {"AB>AB!|&", 1},
        {"AB=AB!|&", 1},

        /* More implication tests */
        {"AB!>", 1},       // A -> NOT B
        {"A!B>", 1},       // NOT A -> B
        {"A!B!>", 1},      // NOT A -> NOT B

        /* More equivalence tests */
        {"AB=!", 1},       // NOT (A IFF B)
        {"AB!=", 1},       // A IFF NOT B
        {"AA!=", 0},       // A IFF NOT A

        /* Negation and contradiction tests */
        {"AA&!", 1},       // NOT (A AND A)
        {"AA!|!", 0},      // NOT (A OR NOT A)
        {"AB&AB!&|!", 1},  // NOT ((A AND B) OR (A AND NOT B))

        /* Tautologies */
        {"AA!|", 1},       // A OR NOT A
        {"AB|AB!||", 1},    // (A OR B) OR (A OR NOT B)
        {"AB&AB&=", 1},    // (A AND B) IFF (A AND B)

        /* More complex satisfiability */
        {"ABC&&!", 1},     // NOT (A AND B AND C)
        {"AB&AC&|", 1},    // (A AND B) OR (A AND C)
        {"AB&AC&|!", 1},   // NOT ((A AND B) OR (A AND C))
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    int passed = 0;

    for (int i = 0; i < num_tests; i++)
    {
        char *formula = strdup(test_cases[i].input);

        int result = sat(formula);

        printf("\nTest Case %d: %s\n", i + 1,
               test_cases[i].input);

        printf("Result:   %d\n", result);
        printf("Expected: %d\n", test_cases[i].expected);

        if (result == test_cases[i].expected)
        {
            passed++;
            printf("\033[32mPASS\033[0m\n");
        }
        else
        {
            printf("\033[31mFAIL\033[0m\n");
        }

        free(formula);
    }

    printf("\n%d/%d tests passed\n", passed, num_tests);

    return passed == num_tests ? 0 : 1;
}
