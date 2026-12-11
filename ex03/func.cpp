#include <cstdint>
#include <string>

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

// boolean RPN evaluator, return 0 or 1 as valid results, 2 if result is invalid
uint32_t eval_formula(const char *input)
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

// int main()
// {
//     uint32_t res = eval_formula("01>");
//     if (res == 2)
//         printf("error\n");
//     printf("res: %c\n", res);
// }
