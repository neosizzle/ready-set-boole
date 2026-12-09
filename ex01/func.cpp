#include <cstdint>
#include <stdio.h>
#include <stdlib.h>

#define SIZE 32

void print_bits(uint32_t num)
{
	for (int i = SIZE - 1; i >= 0; i--)
    {
        printf("%u", (num >> i) & 0b1);
    }
    printf("\n");	
}


// elegant adder, non branching
// inspired from ex00
uint32_t adder(uint32_t a, uint32_t b)
{
    for (int i = 0; i < 32; i++)
    {
        uint32_t carry = (a & b) << 1;

        a = a ^ b;
        b = carry;
    }

    return a;
}

// non branching multplier (constant complexity, but slow)
uint32_t multiplier(uint32_t a, uint32_t b)
{
    uint32_t res = 0;

    for (int i = 0; i < 32; i++)
    {
        uint32_t sum = adder(res, a);

        uint32_t mask = 0u - (b & 1u);

        res = (sum & mask) | (res & ~mask);

        a <<= 1;
        b >>= 1;
    }

    return res;
}


// // fast banching multiplier (log complexity)
// // 3 * 123 = (3 * 100) + (3 * 20) + (3 * 3)
// // 10 * 111 = (10 * 100) + (10 * 10) + (10 * 1)
// uint32_t multiplier(uint32_t a, uint32_t b)
// {
//     uint32_t res = 0;

//     while (b != 0)
//     {
//         if (b & 1)
//             res = adder(res, a);

//         a <<= 1;
//         b >>= 1;
//     }

//     return res;
// }


// // naive approach (linear complexity)
// uint32_t multiplier(uint32_t a, uint32_t b)
// {
// 	int res = 0;


// 	for (size_t i = 0; i < b; i++)
// 	{
// 		res = adder(res, a);
// 	}

// 	return res;
// }