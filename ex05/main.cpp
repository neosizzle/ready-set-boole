#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.hpp"

struct TestCase {
    const char *input;
    const char *expected;
};

static int find_var(const char *vars, int nvars, char c)
{
    for (int i = 0; i < nvars; i++)
        if (vars[i] == c)
            return i;
    return -1;
}

/* Evaluate a postfix formula for one truth-table assignment. */
static int eval_formula(const char *s, unsigned long long assignment,
                        const char *vars, int nvars, int *ok)
{
    int stack[256];
    int top = 0;
    *ok = 1;

    for (const char *p = s; *p; p++) {
        char c = *p;

        if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
            continue;

        if (c >= 'A' && c <= 'Z') {
            int idx = find_var(vars, nvars, c);
            if (idx < 0 || top >= 256) {
                *ok = 0;
                return 0;
            }
            stack[top++] = (int)((assignment >> idx) & 1ULL);
        } else if (c == '!') {
            if (top < 1) {
                *ok = 0;
                return 0;
            }
            stack[top - 1] = !stack[top - 1];
        } else if (c == '&' || c == '|' || c == '>' || c == '=' || c == '^') {
            if (top < 2) {
                *ok = 0;
                return 0;
            }

            int b = stack[--top];
            int a = stack[--top];
            int r;

            if (c == '&')
                r = a & b;
            else if (c == '|')
                r = a | b;
            else if (c == '>')
                r = (!a) | b;
            else if (c == '=')
                r = (a == b);
            else
                r = (a ^ b);

            stack[top++] = r;
        } else {
            *ok = 0;
            return 0;
        }
    }

    if (top != 1) {
        *ok = 0;
        return 0;
    }

    return stack[0];
}

/* Result must only have atom-level negation and & / | operators. */
static int is_nnf(const char *s)
{
    enum { VAR, NEG_VAR, COMPOUND } stack[256];
    int top = 0;

    for (const char *p = s; *p; p++) {
        char c = *p;

        if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
            continue;

        if (c >= 'A' && c <= 'Z') {
            if (top >= 256)
                return 0;
            stack[top++] = VAR;
        } else if (c == '!') {
            if (top < 1 || stack[top - 1] != VAR)
                return 0;
            stack[top - 1] = NEG_VAR;
        } else if (c == '&' || c == '|') {
            if (top < 2)
                return 0;
            top -= 2;
            stack[top++] = COMPOUND;
        } else {
            return 0;
        }
    }

    return top == 1;
}

static void add_vars(const char *s, char *vars, int *nvars)
{
    for (const char *p = s; *p; p++) {
        char c = *p;
        if (c < 'A' || c > 'Z')
            continue;

        int found = 0;
        for (int i = 0; i < *nvars; i++) {
            if (vars[i] == c) {
                found = 1;
                break;
            }
        }
        if (!found && *nvars < 26)
            vars[(*nvars)++] = c;
    }
}

static void sort_vars(char *vars, int nvars)
{
    for (int i = 1; i < nvars; i++) {
        char v = vars[i];
        int j = i - 1;
        while (j >= 0 && vars[j] > v) {
            vars[j + 1] = vars[j];
            j--;
        }
        vars[j + 1] = v;
    }
}

/* Compare input and output over every truth-table row. */
static int equivalent(const char *a, const char *b)
{
    char vars[26];
    int nvars = 0;

    add_vars(a, vars, &nvars);
    add_vars(b, vars, &nvars);
    sort_vars(vars, nvars);

    if (nvars >= 63)
        return 0;

    unsigned long long total = 1ULL << nvars;
    for (unsigned long long mask = 0; mask < total; mask++) {
        int ok_a, ok_b;
        int va = eval_formula(a, mask, vars, nvars, &ok_a);
        int vb = eval_formula(b, mask, vars, nvars, &ok_b);

        if (!ok_a || !ok_b || va != vb)
            return 0;
    }
    return 1;
}


int main(void)
{
    TestCase test_cases[] = {
        // Already in NNF
        {"AB&", "AB&"},
        {"AB|", "AB|"},
        {"A!", "A!"},
        {"AB&C|", "AB&C|"},
        {"A!B&", "A!B&"},

        // Double negation
        {"A!!", "A"},
        {"A!!!", "A!"},
        {"A!!!!", "A"},
        {"AB&!!", "AB&"},
        {"AB|!!", "AB|"},

        // Negation of OR (De Morgan)
        {"AB|!", "A!B!&"},
        {"ABC||!", "A!B!C!&&"},
        {"AB|C|!", "A!B!&C!&"},
        {"AB&C|!", "A!B!|C!&"},

        // Negation of AND (De Morgan)
        {"AB&!", "A!B!|"},
        {"ABC&&!", "A!B!C!||"},
        {"AB&C&!", "A!B!|C!|"},
        {"AB|C&!", "A!B!&C!|"},

        // Negation of AND / OR with nested NOT
        {"A!B&!", "AB!|"},
        {"A!B|!", "AB!&"},
        {"A!B!&!", "AB|"},
        {"A!B!|!", "AB&"},

        // XOR
        {"AB^", "AB!&A!B&|"},
        {"AB!^", "AB& A!B!&|"},
        {"A!B^", "A!B!&AB&|"},
        {"A!B!^", "A!B& A!B!&|"},

        // Negation of XOR (XNOR)
        {"AB^!", "AB& A!B!&|"},
        {"AB!^!", "AB!&A!B&|"},
        {"A!B^!", "A!B!&AB&|"},
        {"A!B!^!", "A!B& A!B!&|"},

        // Double negation of XOR
        {"AB^!!", "AB!&A!B&|"},
        {"AB^!!!", "AB& A!B!&|"},

        // Nested XOR
        {"AB^C^", "AB!&A!B&|C!&AB&A!B!&|C&|"},
        {"AB^C^!", "AB!&A!B&|C!&AB&A!B!&|C&|!"},
        {"AB^CD^&", "AB!&A!B&|CD!&C!D&|&"},
        {"AB^CD^|", "AB!&A!B&|CD!&C!D&||"},

        // XOR mixed with AND / OR
        {"AB^C&", "AB!&A!B&|C&"},
        {"AB^C|", "AB!&A!B&|C|"},
        {"AB^C&!", "AB& A!B!&|C!|"},
        {"AB^C|!", "AB& A!B!&|C!&"},
        {"AB|C^", "AB|C!&A!B!&C&|"},

        // XOR mixed with implication
        {"AB^C>", "AB!&A!B&|!C|"},
        {"AB^C>!", "AB!&A!B&|C&"},
        {"AB^CD^>", "AB!&A!B&|!CD!&C!D&||"},

        // XOR mixed with equality
        {"AB^CD==", "AB!&A!B&|CD&D!C!&|&|"},
        {"AB=CD^^", "AB&A!B!&|CD!&C!D&|!&"},

        // Implication
        {"AB>", "A!B|"},
        {"AB!>", "A!B!|"},
        {"A!B>", "AB|"},

        // Equality
        {"AB=", "A!B|B!A|&"},
        {"AB=!", "AB!&BA!&|"},
        {"AB!=", "A!B!|BA|&"},
        {"A!B=", "AB|B!A!|&"},

        // Negation of implication
        {"AB>!", "AB!&"},
        {"AB>!!", "A!B|"},

        // Nested expressions
        {"AB&C|!", "A!B!|C!&"},
        {"AB|C&!", "A!B!&C!|"},
        {"AB&C|D&!", "A!B!|C!&D!|"},
        {"AB|C|D|!", "A!B!&C!&D!&"},
        {"AB&C&D|!", "A!B!|C!|D!&"},

        // Mixed implication and equality
        {"AB>C&", "A!B|C&"},
        {"AB>C|", "A!B|C|"},
        {"AB=C&", "A!B|B!A|&C&"},
        {"AB>C&!", "AB!&C!|"},
        {"AB&CD>>", "A!B!|C!D||"},

        // More complex expressions
        {"AB&CD&&!", "A!B!|C!D!||"},
        {"AB|CD||!", "A!B!&C!D!&&"},
        {"AB&CD||!", "A!B!|C!D!&&"},
        {"AB|CD&&!", "A!B!&C!D!||"},
        {"AB|CD&|!", "A!B!&C!D!|&"},
        {"AB&CD|&!", "A!B!|C!D!&|"},
        {"A!B!&C!D!&|!", "AB|CD|&"},
        {"AB>CD>|!", "AB!&CD!&&"},
        {"AB=C|", "A!B|B!A|&C|"}
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);

    for (int i = 0; i < num_tests; i++)
    {
        char *result = negation_normal_form(
            strdup(test_cases[i].input)
        );

        printf("\nTest Case %d\n", i + 1);
        printf("Result:   %s\n", result ? result : "(null)");
        printf("Expected: %s\n", test_cases[i].expected);

        int pass = result &&
                   is_nnf(result) &&
                   equivalent(test_cases[i].input, result);

        if (pass)
            printf("\033[32mPASS\033[0m\n");
        else
            printf("\033[31mFAIL\033[0m\n");

        free(result);
    }

    return 0;
}