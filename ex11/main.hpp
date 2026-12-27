#ifndef __MAIN__H__
#define __MAIN__H__
#include <cstdint>
 
double map(uint16_t x, uint16_t y);
std::pair<uint16_t, uint16_t> inverse_map(double code);
void print_bits(uint32_t num);

#endif  //!__MAIN__H__