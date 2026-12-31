#include <cstdint>
#include <string>
#include <stdlib.h>
#include <cstring>


#define MAX_SIZE 128

#define R_NOTNOT 0
#define R_ORNOT 1
#define R_ANDNOT 2
#define R_IMPL 3
#define R_EQ 4
#define R_XOR 5

static constexpr char T    = '1';
static constexpr char F    = '0';
static constexpr char NOT  = '!';
static constexpr char AND  = '&';
static constexpr char OR   = '|';
static constexpr char XOR  = '^';
static constexpr char IMPL = '>';
static constexpr char EQ   = '=';

char *negation_normal_form(char *input);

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

char *charstrdup(char c)
{
    char *res = (char *)malloc(2);
    res[0] = c;
    res[1] = 0;
    return res;
}

void merge_branch(char ***stack_ptr, int is_not)
{
    if (!is_not)
    {
        char *first_component = *(*stack_ptr - 3);
        char *sec_component = *(*stack_ptr - 2);
        char *third_component = *(*stack_ptr - 1);
    
        
        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        memcpy(new_component, first_component, strlen(first_component));
        memcpy(new_component + strlen(first_component), sec_component, strlen(sec_component));
        memcpy(new_component + strlen(first_component) + strlen(sec_component), third_component, strlen(third_component));
    
        
        // TODO: free old stuff here
        char *old_top = strdup(**stack_ptr);
    
        **stack_ptr = 0;
        *(*stack_ptr - 1) = 0;
        *(*stack_ptr - 2) = old_top;
        *(*stack_ptr - 3) = new_component;
    
        *stack_ptr -= 2; 
        return;
    }

    char *first_component = *(*stack_ptr - 2);
    char *sec_component = *(*stack_ptr - 1);

    
    char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
    memcpy(new_component, first_component, strlen(first_component));
    memcpy(new_component + strlen(first_component), sec_component, strlen(sec_component));

    
    // TODO: free old stuff here
    char *old_top = strdup(**stack_ptr);

    **stack_ptr = 0;
    *(*stack_ptr - 1) = old_top;
    *(*stack_ptr - 2) = new_component;

    *stack_ptr -= 1;
    return;
}

void merge_toplevel(char ***stack_ptr)
{
    char *first_component = *(*stack_ptr - 2);
    char *sec_component = *(*stack_ptr - 1);

    char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
    memcpy(new_component, first_component, strlen(first_component));
    memcpy(new_component + strlen(first_component), sec_component, strlen(sec_component));

    
    // TODO: free old stuff here
    char *old_top = strdup(**stack_ptr);

    **stack_ptr = 0;
    *(*stack_ptr - 1) = old_top;
    *(*stack_ptr - 2) = new_component;

    *stack_ptr -= 1; 
    return;
}

int get_rewrite_code(char **stack, char** stack_ptr)
{
    // check length
    if (stack_ptr - stack < 2)
        return -1;

    char curr_last = *stack_ptr[strlen(*stack_ptr) - 1];
    char prev_last = (*(stack_ptr - 1))[strlen(*(stack_ptr - 1)) - 1];

    if (curr_last == IMPL)
        return R_IMPL;

    if (curr_last == EQ)
        return R_EQ;
    
    if (curr_last == XOR)
        return R_XOR;

    if (curr_last == NOT && prev_last == NOT)
        return R_NOTNOT;
    
    if (curr_last == NOT && prev_last == OR)
        return R_ORNOT;

    if (curr_last == NOT && prev_last == AND)
        return R_ANDNOT;

    return -1;
}

void extract_first_sec_cmp_nnf(char ***stack_ptr, char **stack_start, char *first_c, char *sec_c)
{
    // TODO: free new things here
    char **curr_layer = (*stack_ptr - 0);
    char **layer_idx = stack_start;
    char *buf = (char *)calloc(sizeof(char), MAX_SIZE);
    char *buf_idx = buf;
    while (curr_layer - layer_idx >= 0)
    {
        memcpy(buf_idx, *layer_idx, strlen(*layer_idx));
        buf_idx += strlen(*layer_idx);
        layer_idx++;
    }

    char **stack = (char **)calloc(MAX_SIZE, sizeof(char *));
    char **sp_local = stack;
    for (size_t i = 0; i < strlen(buf) - 1; i++)
    {
        char curr_char = buf[i];

        if (is_operand(curr_char))
        {
            *sp_local = (char *)calloc(MAX_SIZE, sizeof(char));
            *sp_local[0] = curr_char;
            ++sp_local;
            continue;
        }
        if (curr_char == NOT)
        {
            (*(sp_local - 1))[strlen(*(sp_local - 1))] = curr_char;
            continue;
        }
        // save elemtns
        char *prev = (*(sp_local - 1));
        char *prev_prev = (*(sp_local - 2));
        
        memcpy(prev_prev + strlen(prev_prev), prev, strlen(prev));
        memcpy(prev_prev + strlen(prev_prev), &curr_char, 1);

        (*(sp_local - 1)) = 0;
        (*(sp_local)) = 0;
        sp_local -= 1;
    }

    strcpy(first_c, *(sp_local - 2));
    strcpy(sec_c, *(sp_local - 1));

    
    // printf("----------------\n");
    // printf("%s\n", buf);
    // printf("1st component: %s, 2nd component: %s\n", *(sp_local - 2), *(sp_local - 1));
    // printf("----------------\n");
    
}

void first_layer_rewrite(char ***stack_ptr, int rewrite_code, char **stack_start)
{
    // TODO: free on rewrite
    if (rewrite_code == R_NOTNOT)
    {
        **stack_ptr = 0;
        *(*stack_ptr - 1) = 0;

        *stack_ptr -= 2;
    }

    if (rewrite_code == R_ORNOT)
    {
        // saves ptr -2 and -3 symbols
        char *first_component = *(*stack_ptr - 2);
        char *sec_component = *(*stack_ptr - 3);


        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *new_component_idx = new_component;
        memcpy(new_component, &AND, 1);
        *(*stack_ptr - 1) = new_component;


        new_component =  (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        *(*stack_ptr - 2) = new_component;



        new_component =  (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component_idx, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        *(*stack_ptr - 3) = new_component;


        **stack_ptr = 0;
        *stack_ptr -= 1;
    }

    if (rewrite_code == R_ANDNOT)
    {
        // saves ptr -2 and -3 symbols
        char *first_component = *(*stack_ptr - 2);
        char *sec_component = *(*stack_ptr - 3);

        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *new_component_idx = new_component;
        memcpy(new_component, &OR, 1);
        *(*stack_ptr - 1) = new_component;

        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        *(*stack_ptr - 2) = new_component;

        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        *(*stack_ptr - 3) = new_component;

        **stack_ptr = 0;
        *stack_ptr -= 1;
    }
        
    if (rewrite_code == R_IMPL)
    {
        char *first_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *sec_component = (char *)calloc(sizeof(char), MAX_SIZE);

        extract_first_sec_cmp_nnf(stack_ptr, stack_start, first_component, sec_component);

        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *new_component_idx = new_component;
        memcpy(new_component, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        *(*stack_ptr - 2) = new_component;

        *(*stack_ptr - 1) = sec_component;

        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component_idx, &OR, 1);
        new_component_idx += 1;
        **stack_ptr = new_component;
    }
        
    if (rewrite_code == R_EQ)
    {
        // extract first and second components from the stack
        char *first_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *sec_component = (char *)calloc(sizeof(char), MAX_SIZE);

        extract_first_sec_cmp_nnf(stack_ptr, stack_start, first_component, sec_component);

        // slot -2: (NOT first_component OR sec_component)
        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *new_component_idx = new_component;
        memcpy(new_component_idx, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        memcpy(new_component_idx, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);
        memcpy(new_component_idx, &OR, 1);
        new_component_idx += 1;
        *(*stack_ptr - 2) = new_component;

        // slot -1: (NOT sec_component OR first_component)
        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component_idx, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);
        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;
        memcpy(new_component_idx, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);
        memcpy(new_component_idx, &OR, 1);
        new_component_idx += 1;
        *(*stack_ptr - 1) = new_component;

        // slot 0 (**stack_ptr): AND operator combining the two clauses
        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;
        memcpy(new_component_idx, &AND, 1);
        new_component_idx += 1;
        **stack_ptr = new_component;
    }
    if (rewrite_code == R_XOR)
    {
        char *first_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *sec_component = (char *)calloc(sizeof(char), MAX_SIZE);

        extract_first_sec_cmp_nnf(stack_ptr, stack_start,
                                first_component, sec_component);

        char *new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        char *new_component_idx = new_component;

        memcpy(new_component_idx, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);

        memcpy(new_component_idx, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);

        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;

        memcpy(new_component_idx, &AND, 1);
        new_component_idx += 1;

        *(*stack_ptr - 2) = new_component;


        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;

        memcpy(new_component_idx, first_component, strlen(first_component));
        new_component_idx += strlen(first_component);

        memcpy(new_component_idx, &NOT, 1);
        new_component_idx += 1;

        memcpy(new_component_idx, sec_component, strlen(sec_component));
        new_component_idx += strlen(sec_component);

        memcpy(new_component_idx, &AND, 1);
        new_component_idx += 1;

        *(*stack_ptr - 1) = new_component;


        new_component = (char *)calloc(sizeof(char), MAX_SIZE);
        new_component_idx = new_component;

        memcpy(new_component_idx, &OR, 1);
        new_component_idx += 1;

        **stack_ptr = new_component;
    }
}

void recursive_rewrite(char ***stack)
{
    char **stack_ptr = *stack;

    while (*stack_ptr)
    {
        // printf("rec rew %s\n", *stack_ptr);
        char *rec_rev_res = negation_normal_form(*stack_ptr);
        *stack_ptr = rec_rev_res;
        stack_ptr++;
    }
    
}

char *negation_normal_form(char *input)
{
    // initialize stack
    char **stack = (char **)calloc(MAX_SIZE, sizeof(char *));
    char **stack_ptr = stack;

    // iterate input and populate stack
    int input_len = strlen(input);
    for (size_t i = 0; i < input_len; i++)
    {

        // copy char
        char *curr_char = (char *)calloc(MAX_SIZE, sizeof(char));
        memcpy(curr_char, input+ i, 1);
        
        // NOTE: stack pointer is populated here
        *stack_ptr = curr_char;

        // check if top of stack pointer is not a ! and > and EQ
        // if not, increment stack_ptr and continue
        if (*stack_ptr[0] != NOT && *stack_ptr[0] != IMPL && *stack_ptr[0] != EQ && *stack_ptr[0] != XOR)
        {
            // printf("rewrite symbol not found %s\n", *stack_ptr);
            // only merge if previous value is operator, not ! because we will recurse it ltr
            // and curren operator is not ! > and EQ
            if (i > 0 && !is_operand(*(stack_ptr-1)[0]))
            {
                // printf("i am now merging this shi rn at %s because %c is an operator\n", *stack_ptr, *(stack_ptr-1)[0]);
                merge_branch(&stack_ptr, *(stack_ptr-1)[0] == NOT);
                // printf("i am done merging this shi rn at %s because %c is an operator\n", *stack_ptr, *(stack_ptr-1)[0]);
            }
            ++stack_ptr;
            continue;
        }
        
        // special interaction between the rewrite operands
        if ((*stack_ptr[0] == EQ || *stack_ptr[0] == IMPL || *stack_ptr[0] == XOR))
        {
            if (*(stack_ptr-1)[0] == NOT)
                merge_toplevel(&stack_ptr);
            
            if (!is_operand(*(stack_ptr-1)[0]) && strlen(*(stack_ptr-1)) == 1)
               merge_branch(&stack_ptr, 0); 
        }

        // get rewrite code via matching engine
        int rewrite_code = get_rewrite_code(stack, stack_ptr);
        
        // printf("rewirte code is %d, i is %d\n", rewrite_code, i);

        // invalid length
        if (rewrite_code < 0)
        {
            // printf("rewrite type not found %s\n", *stack_ptr);
            ++stack_ptr;
            continue;
        }

        // printf("rewriting %s, rewirte code is %d, i is %d\n", *stack_ptr, rewrite_code, i);
        

        // first layer rewrite
        first_layer_rewrite(&stack_ptr, rewrite_code, stack);

        // recursive rewrite
        recursive_rewrite(&stack);


        // NOTE: stack pointer is moved here
        stack_ptr++;
    }

    // free and concat
    char *res = (char *)calloc(sizeof(char), MAX_SIZE);
    char *res_ptr = res;
    stack_ptr = stack;
    while (*stack_ptr)
    {
        // printf("concating %s \n", *stack_ptr);
        res_ptr = (char *)memcpy(res_ptr, *stack_ptr, strlen(*stack_ptr));
        res_ptr += strlen(*stack_ptr);
        char **tmp = stack_ptr + 1;
        free(*stack_ptr);
        stack_ptr = tmp;
    }

    return res;
}


// int main()
// {
//     char *formula = "AB&!!";
//     char *res = negation_normal_form(formula);
//     printf("========\n%s\n", res);
// }
