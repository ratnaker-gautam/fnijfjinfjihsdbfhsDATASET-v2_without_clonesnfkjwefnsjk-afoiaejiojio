//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 1000
#define MAX_OPERATIONS 5

// Define a struct to hold the arithmetic expression and its result
typedef struct {
    char op[2]; // operator (e.g. +, -, *, /)
    int num1, num2; // numbers in the expression
    int result; // the result of the expression
} expression;

// Function to parse the input expression and evaluate it
expression parse_expression(char* str) {
    expression exp;
    char* token;

    // Split the input string into tokens using whitespace
    token = strtok(str, " ");

    // Parse the first token (operator)
    exp.op[0] = *token;

    // Parse the second token (first number)
    token = strtok(NULL, " ");
    exp.num1 = atoi(token);

    // Parse the third token (second number)
    token = strtok(NULL, " ");
    exp.num2 = atoi(token);

    // Evaluate the expression and store the result
    if (exp.op[0] == '+') {
        exp.result = exp.num1 + exp.num2;
    } else if (exp.op[0] == '-') {
        exp.result = exp.num1 - exp.num2;
    } else if (exp.op[0] == '*') {
        exp.result = exp.num1 * exp.num2;
    } else if (exp.op[0] == '/') {
        exp.result = exp.num1 / exp.num2;
    }

    return exp;
}

// Function to print the expression and its result
void print_expression(expression exp) {
    printf("Expression: %c%d%c%d\n", exp.op[0], exp.num1, exp.op[1], exp.num2);
    printf("Result: %d\n", exp.result);
}

int main() {
    srand(time(NULL)); // seed the random number generator

    // Create an array of integers to store the random numbers
    int numbers[MAX_NUMBER];
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = rand() % 100;
    }

    // Create an array of strings to store the arithmetic expressions
    char expressions[MAX_OPERATIONS][50];
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        expressions[i][0] = '-'; // initialize the first character to -
        for (int j = 1; j < 50; j++) {
            expressions[i][j] = ' '; // initialize the rest of the characters to space
        }
        expressions[i][49] = '\0'; // null terminate the string
    }

    // Prompt the user to enter an arithmetic expression
    printf("Enter an arithmetic expression using +, -, *, /, or ^ (no spaces): ");

    // Read the user's input into the first expression
    char expression1[50];
    fgets(expression1, 50, stdin);
    expression1[49] = '\0'; // null terminate the string

    // Parse the first expression and store its result
    expression exp1 = parse_expression(expression1);
    print_expression(exp1);

    // Prompt the user to enter another expression
    printf("Enter another arithmetic expression using +, -, *, /, or ^ (no spaces): ");

    // Read the user's input into the second expression
    char expression2[50];
    fgets(expression2, 50, stdin);
    expression2[49] = '\0'; // null terminate the string

    // Parse the second expression and store its result
    expression exp2 = parse_expression(expression2);
    print_expression(exp2);

    // Prompt the user to enter a third expression
    printf("Enter another arithmetic expression using +, -, *, /, or ^ (no spaces): ");

    // Read the user's input into the third expression
    char expression3[50];
    fgets(expression3, 50, stdin);
    expression3[49] = '\0'; // null terminate the string

    // Parse the third expression and store its result
    expression exp3 = parse_expression(expression3);
    print_expression(exp3);

    // Prompt the user to enter a fourth expression
    printf("Enter another arithmetic expression using +, -, *, /, or ^ (no spaces): ");

    // Read the user's input into the fourth expression
    char expression4[50];
    fgets(expression4, 50, stdin);
    expression4[49] = '\0'; // null terminate the string

    // Parse the fourth expression and store its result
    expression exp4 = parse_expression(expression4);
    print_expression(exp4);

    // Print the results of all four expressions
    printf("Expressions:");
    for (int i = 0; i < 4; i++) {
        printf("\nExpression %d: %s", i + 1, expressions[i]);
        printf("Result: %d\n", exp1.result + exp2.result + exp3.result + exp4.result);
    }

    return 0;
}