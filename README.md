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


