#include <cstdint>
#include <string>
#include <stdlib.h>
#include <map>
#include <set>
#include <iostream>
#include <vector>

#include <cstdint>
#include <string>

#define MAX_SIZE 2048
#define T '1'
#define F '0'
#define IN_START 'A'
#define NOT '!'
#define AND '&'
#define OR '|'
#define XOR '^'
#define IMPL '>'
#define EQ '='


void print_vector(std::vector<int>& nums) {
    for (int x : nums) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

void print_nested_vector(std::vector<std::vector<int>>& nums) {
    for (std::vector<int>& inner : nums) {
        print_vector(inner);
    }
}

std::vector<int> set_intersection(std::vector<int> a, std::vector<int> b) {
    std::vector<int> res;
    for (int x : a)
        if (std::find(b.begin(), b.end(), x) != b.end())
            res.push_back(x);
    return res;
}

std::vector<int> set_union(std::vector<int> a, std::vector<int> b) {
    std::vector<int> res = a;
    for (int x : b)
        if (std::find(res.begin(), res.end(), x) == res.end())
            res.push_back(x);
    return res;
}

std::vector<int> set_xor(std::vector<int> a, std::vector<int> b) {
    std::vector<int> res;

    for (int x : a)
        if (std::find(b.begin(), b.end(), x) == b.end())
            res.push_back(x);

    for (int x : b)
        if (std::find(a.begin(), a.end(), x) == a.end())
            res.push_back(x);

    return res;
}

std::vector<int> set_complement(
    std::vector<int> a,
    std::vector<std::vector<int>> universe
) {
    std::vector<int> res;

    for (const auto& s : universe)
        for (int x : s)
            if (std::find(a.begin(), a.end(), x) == a.end() &&
                std::find(res.begin(), res.end(), x) == res.end())
                res.push_back(x);

    return res;
}

std::vector<int> set_material_condition(
    std::vector<int> a,
    std::vector<int> b,
    std::vector<std::vector<int>> universe
) {
    return set_union(set_complement(a, universe), b);
}

std::vector<int> set_equal(
    std::vector<int> a,
    std::vector<int> b,
    std::vector<std::vector<int>> universe
) {
    std::vector<int> intersect = set_intersection(a, b);
    std::vector<int> intersect_complement = set_intersection(set_complement(a, universe), set_complement(b, universe));

    return set_union(intersect, intersect_complement);
}

uint32_t is_operand(char c)
{
    return (c != NOT &&
        c != AND &&
        c != OR  &&
        c != XOR &&
        c != IMPL &&
        c != EQ
        );
}

uint32_t convert_to_bit(char c)
{
    return c - '0';
}

char convert_to_char(uint32_t b)
{
    return b + '0';
}

uint32_t imply(uint32_t a, uint32_t b) {
    return !a || b;
}

// boolean RPN evaluator, return 0 or 1 as valid results, 2 if result is invalid
std::vector<int> eval_set(const char *input, std::vector<std::vector<int>> sets)
{
    std::vector<std::vector<int>> stack;
    int input_len = strlen(input);

    for (size_t i = 0; i < input_len; i++)
    {
        char curr_input = input[i];

        // if this is just an operand, add to stack
        if (is_operand(curr_input))
        {
            std::vector<int> set = sets.at(curr_input - IN_START);
            stack.push_back(set);
            continue;
        }

        //  do operation stuff, if branch hell here
        if (input[i] == AND)
        {
            std::vector<int> set_b = stack.back();
            stack.pop_back();

            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_intersection(set_a, set_b)); 
        }
        if (input[i] == OR)
        {
            std::vector<int> set_b = stack.back();
            stack.pop_back();

            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_union(set_a, set_b)); 
        }
        if (input[i] == EQ)
        {
            std::vector<int> set_b = stack.back();
            stack.pop_back();

            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_equal(set_a, set_b, sets)); 
        }
        if (input[i] == XOR)
        {
            std::vector<int> set_b = stack.back();
            stack.pop_back();

            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_xor(set_a, set_b)); 
        }
        if (input[i] == IMPL)
        {
            std::vector<int> set_b = stack.back();
            stack.pop_back();

            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_material_condition(set_a, set_b, sets)); 
        }
        if (input[i] == NOT)
        {
            std::vector<int> set_a = stack.back();
            stack.pop_back();

            stack.push_back(set_complement(set_a, sets)); 
        }
    }
    
    return stack[0];
}



// int main()
// {
//     std::vector<std::vector<int>> sets = {
//         {1, 2, 3},
//         {4, 5, 6},
//         {7, 8, 9}
//     };

//     std::vector<int> res = eval_set("AB&", sets);

//     printf("==================\n");
//     print_vector(res);
// }
