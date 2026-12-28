# APC Calculator

An arbitrary precision calculator in C. It works with whole numbers too large for normal C types by storing each digit in a doubly linked list.

## Features

| Operator | Operation |
|---|---|
| `+` | Addition |
| `-` | Subtraction |
| `x` | Multiplication |
| `/` | Division (whole number result) |
| `%` | Modulus |
| `^` | Power |

It accepts positive and negative numbers, and handles cases such as division by zero.

## Project structure

```text
apc-calculator/
├── main.c          Reads the expression and picks the operation
├── operations.c    Arithmetic and linked list functions
├── validate.c      Checks the operands and operator
├── apc.h           Shared structure and declarations
├── makefile        Build rules
└── README.md
```

## Build and run

```bash
make
./a.out 99999999999999999999 + 1
```

Put spaces around the operator. Run `make clean` to remove the build files.

## Terminal preview

```text
-------------------------------------------------------------------------------------------
                                    APC CALCULATOR
-------------------------------------------------------------------------------------------
List 1 created
99999999999999999999
List 2 created
1
flag1--->0 flag2--->0
Addition of 99999999999999999999 and 1 is : 100000000000000000000
```

## Author

Kavya S Hugar
