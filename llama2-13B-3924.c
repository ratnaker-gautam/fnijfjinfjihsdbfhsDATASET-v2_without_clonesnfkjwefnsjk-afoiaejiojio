//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to represent a mathematical expression
typedef struct {
    char op; // operator (e.g. +, -, *, /)
    double num1, num2; // numerators
    double result; // result of the expression
} expr_t;

// Function to parse a mathematical expression and evaluate it
double evaluate(char *expr) {
    // Create a struct to represent the expression
    expr_t exp;
    exp.op = expr[0];
    exp.num1 = atof(expr + 1);
    exp.num2 = atof(expr + 2);
    exp.result = 0;

    // Evaluate the expression based on the operator
    switch (exp.op) {
        case '+':
            exp.result = exp.num1 + exp.num2;
            break;
        case '-':
            exp.result = exp.num1 - exp.num2;
            break;
        case '*':
            exp.result = exp.num1 * exp.num2;
            break;
        case '/':
            exp.result = exp.num1 / exp.num2;
            break;
        default:
            printf("Invalid operator\n");
            return 0;
    }

    return exp.result;
}

int main() {
    // Example usage of the evaluate function
    double result = evaluate("3 * 4 + 2");
    printf("Result: %f\n", result);

    // Example usage of the evaluate function with multiple expressions
    result = evaluate("2 + 3 * 4 - 5");
    printf("Result: %f\n", result);

    return 0;
}