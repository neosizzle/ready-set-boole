#include <cstdint>
#include <string>
#include <stdlib.h>
#include <map>
#include <set>
#include <iostream>


#define MAX_SIZE 2048
#define T '1'
#define F '0'
#define NOT '!'
#define AND '&'
#define OR '|'
#define XOR '^'
#define IMPL '>'
#define EQ '='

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

// boolean RPN evaluator, return 0 or 1 as valid results, 2 if result is invalid
char eval_formula(const char *input)
{
    char stack[MAX_SIZE] = {};
    int stack_ptr = 0;
    int input_len = strlen(input);

    if (input_len >= MAX_SIZE)
        return 2;
    
    for (size_t i = 0; i < input_len; i++)
    {
        // if this is just plain T or F values, add in stack
        if (input[i] == T || input[i] == F) 
        {
            stack[stack_ptr++] = input[i];
            continue;
        }

        // check if operation is valid
        if (stack_ptr < 2 && input[i] != NOT)
            return 2;

        // else, do operation stuff, if branch hell here
        if (input[i] == AND)
        {
            stack[stack_ptr - 2] = convert_to_char(convert_to_bit(stack[stack_ptr - 1]) & convert_to_bit(stack[stack_ptr - 2]));
            --stack_ptr;
        }
        if (input[i] == OR)
        {
            stack[stack_ptr - 2] = convert_to_char(convert_to_bit(stack[stack_ptr - 1]) | convert_to_bit(stack[stack_ptr - 2]));
            --stack_ptr;
        }
        if (input[i] == XOR)
        {
            stack[stack_ptr - 2] = convert_to_char(convert_to_bit(stack[stack_ptr - 1]) ^ convert_to_bit(stack[stack_ptr - 2]));
            --stack_ptr;
        }
        if (input[i] == EQ)
        {
            stack[stack_ptr - 2] = convert_to_char(convert_to_bit(stack[stack_ptr - 1]) == convert_to_bit(stack[stack_ptr - 2]));
            --stack_ptr;
        }
        if (input[i] == IMPL)
        {
            stack[stack_ptr - 2] = convert_to_char(imply(convert_to_bit(stack[stack_ptr - 2]), convert_to_bit(stack[stack_ptr - 1])));
            --stack_ptr;
        }
        if (input[i] == NOT)
            stack[stack_ptr - 1] = convert_to_char(!convert_to_bit(stack[stack_ptr - 1]));
    }
    
    if (stack_ptr > 1)
        return 2;
    return stack[0];
}

void recurse(const char *formula, char *curr_perm, int current_perm_len, int n_variables, std::set<uint32_t> &res_set)
{
    if (current_perm_len == n_variables)
    {
        // do stuff here, full perm in curr_perm
        // do replacement
        char *formula_dup = strdup(formula);
        int formula_len = strlen(formula);

        // create a map of symbols and their repalcements
        std::map<char, char> symbol_map;

        // populate map and fill
        int curr_operand_idx = 0;
        for (size_t i = 0; i < formula_len; i++)
        {
            char curr_symbol = formula_dup[i];

            if (is_operand(curr_symbol))
            {
                // symbol not found
                if (symbol_map.find(curr_symbol) == symbol_map.end())
                    symbol_map.insert({curr_symbol, curr_perm[curr_operand_idx++]});
                formula_dup[i] = symbol_map.at(curr_symbol); 
            }
        }
        
        // do evaluation
        const char* formula_input = formula_dup;
        uint32_t res = eval_formula(formula_input);
        free(formula_dup);

        printf("| ");
        for (size_t i = 0; i < n_variables; i++)
        {
            printf("%c | ", curr_perm[i]);
        }
        printf("%c |\n", res);
        res_set.insert(convert_to_bit(res));
        return;
    }
    curr_perm[current_perm_len] = '0';
    recurse(formula, curr_perm, current_perm_len + 1, n_variables, res_set);

    curr_perm[current_perm_len] = '1';
    recurse(formula, curr_perm, current_perm_len + 1, n_variables, res_set);
}

int sat(char *formula)
{
    std::set<uint32_t> res_set;
    int formula_len = strlen(formula);
    std::set<char> var_set;

    // iterate the formula to find out how many variables
    for (size_t i = 0; i < formula_len; i++)
    {
        if (is_operand(formula[i]) && (var_set.find(formula[i]) == var_set.end()))
            var_set.insert(formula[i]);
    }
    

    // print header
    printf("| ");
    for (char var : var_set)
    {
        printf("%c | ", var);
    }
    printf("= |\n");

    printf("|");
    for (size_t i = 0; i < var_set.size() + 1; i++)
    {
        printf("---|");
    }
    printf("\n");

    // generate permutations and do print at the same time
    int current_perm_len = 0;
    char *current_perm = (char *)calloc(var_set.size(), sizeof(char));

    recurse(formula, current_perm, current_perm_len, var_set.size(), res_set);
    return (res_set.find(1) != res_set.end());
}

// int main()
// {
//     char *formula = "AB|AB!|";
//     int res = sat(formula);
//     printf("=========\n");
//     printf("%d\n", res);
// }
