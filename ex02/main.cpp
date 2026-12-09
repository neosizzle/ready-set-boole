
#include <stdio.h>
#include <stdint.h>
#include "main.hpp"

int main(int argc, char const *argv[])
{
    uint32_t test_cases[] = {
        0b0000,
        0b0001,
        0b0010,
        0b0011,
        0b0100,
        0b0101,
        0b0110,
        0b0111,
        0b1000,
        0b1001,
        0b1010,
        0b1111,
        0xFFFFFFFF
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    for (int i = 0; i < num_tests; i++)
    {
        uint32_t a = test_cases[i];
        uint32_t res = gray_code(a);
        uint32_t expected = a ^ (a >> 1);

        printf("\nTest Case %d\n", i + 1);

        printf("Input:    ");
        print_bits(a);

        printf("Result:   ");
        print_bits(res);

        printf("Expected: ");
        print_bits(expected);

        if (res == expected)
            printf("\033[32mPASS\033[0m\n");
        else
            printf("\033[31mFAIL\033[0m\n");
    }

    return 0;
}
