#include <stdio.h>
#include <stdint.h>
#include "main.hpp"

int main(int argc, char const *argv[])
{
    struct TestCase {
        const char *input;
        uint32_t expected;
    };

    TestCase test_cases[] = {
        // AND
        {"00&", 0},
        {"01&", 0},
        {"10&", 0},
        {"11&", 1},

        // OR
        {"00|", 0},
        {"01|", 1},
        {"10|", 1},
        {"11|", 1},

        // XOR
        {"00^", 0},
        {"01^", 1},
        {"10^", 1},
        {"11^", 0},

        // NOT
        {"0!", 1},
        {"1!", 0},

        // Implication
        {"00>", 1},
        {"01>", 1},
        {"10>", 0},
        {"11>", 1},

        // Equality
        {"00=", 1},
        {"01=", 0},
        {"10=", 0},
        {"11=", 1},

        // Compound expressions
        {"101&&", 0},
        {"101||", 1},
        {"101^^", 0},

        // Mixed operators
        {"101&|", 1},
        {"101|&", 1},
        {"101^&", 1},
        {"101&^", 1},
        {"101|^", 0},
        {"101^|", 1},

        // Complex expressions
        {"101101&&&|&", 0},
        {"101101|||&^", 1},
        {"101101^&|&^", 1},
        {"110101&&|^&", 1},
        {"111010&|^&&", 1},

        // Expressions involving NOT
        {"10!&", 1},
        {"10!|", 1},
        {"101!&|", 1},
        {"101!^&", 0},
        {"101!!&|", 1},


        // Longer interleaved expressions
        {"10|1&0|1^", 0},
        {"11&0|1^0&", 0},
        {"01^1|0&1^", 1},
        {"10&1|1^0|", 0},
        {"11|0&1^1|", 1},
        {"10^1&0|1^", 0},

        // With NOT
        {"10|1!&", 0},
        {"11&0!|", 1},
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    for (int i = 0; i < num_tests; i++)
    {
        const char *input = test_cases[i].input;
        uint32_t res = convert_to_bit(eval_formula(input));
        uint32_t expected = test_cases[i].expected;

        printf("\nTest Case %d\n", i + 1);
        printf("Input:    %s\n", input);
        printf("Result:   %u\n", res);
        printf("Expected: %u\n", expected);

        if (res == expected)
            printf("\033[32mPASS\033[0m\n");
        else
            printf("\033[31mFAIL\033[0m\n");
    }

    return 0;
}