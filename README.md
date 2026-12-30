# ready-set-boole

A small boolean algebra fun project yay

## Requirements
- cmake 4.1.2
- uv 0.0.22

## Binary addition
Addition of a fixed size integer starts with the least significant bit (rightmost bit). The addition operation itself is done with the XOR operator.

| A | B | A XOR B |
|---|---|---------|
| 0 | 0 |    0    |
| 0 | 1 |    1    |
| 1 | 0 |    1    |
| 1 | 1 |    0    |

For the 1,1 case, there will be a carry over operation to the next significant digit. The operations will propagate into the whole integer object. A more elegant approach would be to continously do addition without carrying and calculate carry of all bits (vectorize).

![visualization here](assets/ex00.gif)

Example: `1011 + 1101`
1. `1011 ^ 1101` adding all values together without carries ` = 00110 `
2. `1011 & 1101` to get the carries `= 1001`
3. Shift the carries left `1001 << 1 = 10010`
4. Now add the uncarried sum with the shifted carries and repeat.

```
00110 ^ 10010 = 10100
(00110 & 10010) << 1 = 00100

10100 ^ 00100 = 10000
(10100 & 00100) << 1 = 01000

10000 ^ 01000 = 11000
(10000 & 01000) << 1 = 0
```
5. Stop when carry is 0.

## Binary multiplication
A naive way to implement this is to repeatedly run the adder in a loop. There is a more eleganet method, using the distributive property of multiplication

$$
a(b+c) = ab + ac
$$

For example,

$$
12(12) = 12 (10 + 2) \\
 = 12(10) + 12 (2) \\
 = 120 + 24 \\
 = 144 \\
$$

Notice we chose the decomposition with the base inside `12(10 + 2)`. This is because multiplication of base 2 just needs to do bit shift in binary, which can save extra time compoared to repeated adder use.

![visualization here](assets/ex01.gif)

## Gray code
The gray code is another binary represntation of a number. Compared to normal binarys base 2 representation, a gray code of a number is represented in a way such that the increment and decrement of that number (regardless of any value) only requires a change of 1 bit.

The conversion is done by having a numbers base 2 representation and shifting right before XORing it. `n ^ (n >> 1)`

![visualization here](assets/ex02.gif)

## Rewrite rules 
Rewrite rules allow us to transform a logical expression into another equivalant expression, Such rules are like

Elimination of double negation

$$
(\neg \neg A) <=> A
$$

Material conditions

$$
(A => B) <=> (\neg A \vee B)
$$

De Morgan's Laws

$$
\neg (A \wedge B)(\neg A \vee \neg B)
$$

$$
\neg (A \vee B)(\neg A \wedge \neg B)
$$

Distributive Laws

$$
(A \wedge (B \vee C))((A \wedge B) \vee (A \wedge C))
$$

$$
(A \vee (B \wedge C))((A \vee B) \wedge (A \vee C))
$$

## NNF, CNF and SAT solvers
Negation normal form is a format for boolean formula such that negation (NOT) signs occurs immediately before variables, and there are no implication or equality signs in the formula, only Conjunction (AND), disjunction (OR) and negation (NOT). This is done by replacing certain strings in the formula with a more basic version via rewrite rules. The purpose of NNF is to act as a prerequisite to the later CNF, which is used for optimization of SAT solvers.

The next step after NNF, conjunctive normal form is a format for NNF such that Conjunctions and always outside disjunctions. This is also done via rewrite rules. 

A satisfiability solver is a solver that determines if have a true result. The naive way is to try all the combinations of the operands and search for a true combination. However, when the formula is in CNF, the SAT solver is able to do unit propagation where it assigns an operand the value required to satisfy a clause containing only one unassigned operand, then simplifies the remaining formula based on that assignment.

![visualization here](assets/ex05.gif)

## Space filling curves
A space filling curve is a function that converts a 2d coordinate into a 1d coordinate. Compared to normal projection functions, a space filling curve covers every point in the 2d space.

In other words, every 1d number should have only 1 2d coordinate mapping. It is very similar to a multi input hash in terms of representation. However, hashes generatlly does not preserve locality relationsjps due to their purpose being secure, while space filing curves usually do.

![visualization here](assets/ex10.gif)
