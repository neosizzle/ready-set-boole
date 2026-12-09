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


uint32_t gray_code(uint32_t n)
{
    return n ^ (n >> 1);
}
