#include <cstdint>
#include <string>
#include <stdlib.h>
#include <map>
#include <set>
#include <iostream>
#include <vector>
#include <cstdint>

#define SIZE 32

void print_bits(uint32_t num)
{
	for (int i = SIZE - 1; i >= 0; i--)
    {
        printf("%u", (num >> i) & 0b1);
    }
    printf("\n");	
}

uint32_t get_bit(uint16_t num, int n) {
    return (num >> n) & 0b1;
}

uint32_t set_bit(uint32_t num, int n, int b)
{
	if (n < 0 || n >= SIZE || (b != 0 && b != 1))
    {
        printf("Invalid values\n");
        exit(-1);
    }
	if (b == 1)
		return num | (0b1 << n);
	return num & ~(0b1 << n);
}


uint32_t pad_bits(uint16_t input, int offset)
{
    uint32_t res = 0;

    for (size_t i = 0; i <16; i++)
    {
        int bit = get_bit(input, i);
        int pos = ((i) * 2) + offset;
        res = set_bit(res, pos, bit);
    }

    return res;
}

float map(uint16_t x, uint16_t y)
{
    uint32_t x_padded = pad_bits(x, 0); 
    uint32_t y_padded = pad_bits(y, 1); 
    uint32_t morton_code = x_padded | y_padded;
    float morton_code_normalized = (float)morton_code / (float)UINT32_MAX;

    return morton_code_normalized;
}

// int main()
// {
//     float res = map(5, 3);
    

//     printf("==================\n");
//     printf("%.10f\n", res);
// }
