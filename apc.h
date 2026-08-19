/*
 * Common declarations used by the calculator files.
 * Each big number is stored as a doubly linked list of decimal digits.
 */
#ifndef STRUCTURE
#define STRUCTURE

#include<stdio.h>   
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

// Common return values and comparison results.
#define FAILURE -1
#define SUCCESS 0
#define GREATER 1
#define SMALLER -1
#define EQUAL 0
// Values used to remember the sign of each number.
#define positive 1
#define negative -1
#define no_sign 0

// Operand signs and the sign used when printing the answer.
extern int flag1;
extern int flag2;
extern int sign;

// One node stores one digit and links to the digits on both sides.
typedef struct double_l{
    int data;
    struct double_l *prev;
    struct double_l *next;
}double_list;

// Checks the command-line operands and operator.
int validate_inputs(int argc,char *argv[]);
// Checks that both operands are valid signed integers.
int valid(char *,char *);
// Converts the operand strings into digit lists.
void create_list(char *,char *,double_list **,double_list **,double_list **,double_list **);

// Arithmetic operations work on the digit lists and build a result list.
int addition(double_list *,double_list *,double_list **,double_list **);
int subtraction(double_list *,double_list*,double_list **,double_list **);
int multiplication(double_list *,double_list *,double_list **,double_list **);
int division(double_list *,double_list *,double_list *,double_list *,double_list **,double_list **,char);
int power(double_list*,double_list*,double_list*,double_list*,double_list **,double_list **);

// Prints a number from the first digit to the last digit.
void display_list(double_list *);

// Basic helpers used to create, compare, clean, and delete lists.
int insert_last(double_list **,double_list **,int);
int insert_first(double_list **, double_list **, int);
int compare_list(double_list *,double_list *);
void remove_zeros(double_list **,double_list **);
void delete_list(double_list **,double_list **);

#endif
