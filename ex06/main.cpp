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

/*
 * Result must be in CNF:
 *  - only variables, '!', '&' and '|'
 *  - '!' applies directly to a variable
 *  - '|' only combines literals or other disjunctions (no '&' below a '|')
 *  - '&' may combine anything
 */
static int is_cnf(const char *s)
{
    enum { VAR, NEG_VAR, CLAUSE, CONJ } stack[256];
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
        } else if (c == '|') {
            if (top < 2)
                return 0;
            if (stack[top - 1] == CONJ || stack[top - 2] == CONJ)
                return 0;
            top -= 2;
            stack[top++] = CLAUSE;
        } else if (c == '&') {
            if (top < 2)
                return 0;
            top -= 2;
            stack[top++] = CONJ;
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
        // Already in CNF
        {"AB|C&", "AB|C&"},
        {"A!", "A!"},
        {"AB|", "AB|"},
        {"AB&", "AB&"},
        {"A!B!|C&", "A!B!|C&"},
        {"A!!", "A"},

        // Distribution of | over &
        {"AB&C|", "AC|BC|&"},
        {"ABC&|", "AB|AC|&"},
        {"AB&CD&|", "AC|BC|&AD|BD|&&"},
        {"AB&CD&&E|", "AE|BE|&CE|DE|&&"},
        {"AB&CD&|E|", "AC|E|BC|E|&AD|E|BD|E|&&"},
        {"AB&CD&|EF&|", "AC|E|BC|E|&AD|E|BD|E|&&AC|F|BC|F|&AD|F|BD|F|&&&"},

        // Negation (De Morgan) then CNF
        {"AB&!", "A!B!|"},
        {"AB|!", "A!B!&"},
        {"AB|C&!", "A!C!|B!C!|&"},
        {"AB|!C!&", "A!B!&C!&"},
        {"AB&!C!|", "A!B!|C!|"},

        // Implication
        {"AB>", "A!B|"},
        {"AB>!", "AB!&"},
        {"AB>C>", "AC|B!C|&"},
        {"AB|!C>", "AB|C|"},
        {"ABC>>", "A!B!C||"},

        // Equivalence
        {"AB=", "A!B|B!A|&"},
        {"AB=!", "AB|B!B|&AA!|B!A!|&&"},
        {"AB=C>", "AB|C|B!B|C|&AA!|C|B!A!|C|&&"},
        {"AB=C&", "A!B|B!A|&C&"},

        // XOR
        {"AB^", "AB|A!B!|&"},
        {"A!B^", "AB!|A!B|&"},
        {"BC^A^", "AB|C|AB!|C!|&A!B|C!|&A!B!|C|&&"},

        // Complex
        {"AB>BC>&AC>>", "AB|A!C||B!B|A!C||&AC!|A!C||B!C!|A!C||&&"},
        {"AB&C>D|!", "AB&C!&D!&"},
        {"AB=CD=|", "A!B|C!D||B!A|C!D||&A!B|D!C||B!A|D!C||&&"},
    };

    int num_tests = sizeof(test_cases) / sizeof(test_cases[0]);
    int passed = 0;

    for (int i = 0; i < num_tests; i++)
    {
        char *result = conjunctive_normal_form(
            strdup(test_cases[i].input)
        );

        printf("\nTest Case %d: %s\n", i + 1, test_cases[i].input);
        printf("Result:   %s\n", result ? result : "(null)");
        printf("Expected: %s\n", test_cases[i].expected);

        int cnf = result && is_cnf(result);
        int equiv = result && equivalent(test_cases[i].input, result);
        int pass = cnf && equiv;

        if (pass) {
            passed++;
            printf("\033[32mPASS\033[0m");
            if (strcmp(result, test_cases[i].expected) != 0)
                printf(" (equivalent, not an exact match)");
            printf("\n");
        } else {
            printf("\033[31mFAIL\033[0m");
            if (result && !cnf)
                printf(" (not in CNF)");
            if (result && !equiv)
                printf(" (not equivalent to input)");
            printf("\n");
        }

        free(result);
    }

    printf("\n%d/%d tests passed\n", passed, num_tests);
    return passed == num_tests ? 0 : 1;
}