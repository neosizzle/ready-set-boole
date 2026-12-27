#include <cstdint>
#include <string>
#include <stdlib.h>
#include <map>
#include <set>
#include <iostream>
#include <vector>
#include <cstdint>
#include <utility>

#define SIZE 32

void print_bits_16(uint32_t num)
{
	for (int i = 16 - 1; i >= 0; i--)
    {
        printf("%u", (num >> i) & 0b1);
    }
    printf("\n");	
}

void print_bits(uint32_t num)
{
	for (int i = SIZE - 1; i >= 0; i--)
    {
        printf("%u", (num >> i) & 0b1);
    }
    printf("\n");	
}

uint32_t get_bit(uint32_t num, int n) {
    return (num >> n) & 0b1;
}

uint16_t get_bit_16(uint16_t num, int n) {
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
        int bit = get_bit_16(input, i);
        int pos = ((i) * 2) + offset;
        res = set_bit(res, pos, bit);
    }

    return res;
}

std::pair<uint16_t, uint16_t> inverse_map(double code)
{
    double morton_code = (double)code * (double)UINT32_MAX;

    // seperate them
    uint16_t x = 0;
    uint16_t y = 0;

    for (size_t i = 0; i < 32; i++)
    {
        int curr_bit = get_bit((uint32_t)morton_code, i);
        if (i % 2 == 0)
        {
            int pos = (i + 1) / 2;
            x = set_bit(x, pos, curr_bit);
            continue;
        }
        int pos = (i) / 2;
        y = set_bit(y, pos, curr_bit);

    }
    
    return {x, y};
}


double map(uint16_t x, uint16_t y)
{
    uint32_t x_padded = pad_bits(x, 0); 
    uint32_t y_padded = pad_bits(y, 1);

    uint32_t morton_code = x_padded | y_padded;
    double morton_code_normalized = (double)morton_code / (double)UINT32_MAX;


    return morton_code_normalized;
}

// int main()
// {
//     double code = map(65535, 0);
//     std::pair<uint16_t, uint16_t> res = inverse_map(code);
    

//     printf("==================\n");
//     printf("%d %d\n", res.first, res.second);
// }
