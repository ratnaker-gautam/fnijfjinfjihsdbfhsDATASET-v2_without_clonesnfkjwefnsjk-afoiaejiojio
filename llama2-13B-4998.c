//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a structure to represent mathematical expressions
typedef struct {
    char op;   // operator (e.g. +, -, *, /)
    int num1, num2; // numerical values
} expression;

// Function to parse mathematical expressions
expression parse(char *str) {
    // Tokenize the input string into individual characters
    char *token = strtok(str, " ");

    // Initialize the expression structure with the first token
    expression exp;
    exp.op = *token;
    exp.num1 = atoi(token);

    // Loop through remaining tokens and add them to the expression
    while (token = strtok(NULL, " ")) {
        // Check for numerical values
        if (isdigit(token[0])) {
            exp.num2 = atoi(token);
            exp.op = '+';  // assume addition by default
        }
        // Check for operators
        else if (token[0] == '+') {
            exp.op = '+';
        } else if (token[0] == '-') {
            exp.op = '-';
        } else if (token[0] == '*') {
            exp.op = '*';
        } else if (token[0] == '/') {
            exp.op = '/';
        }
    }

    return exp;
}

// Function to evaluate the parsed expression
double evaluate(expression exp) {
    double result;

    // Handle basic arithmetic operations
    switch (exp.op) {
        case '+':
            result = exp.num1 + exp.num2;
            break;
        case '-':
            result = exp.num1 - exp.num2;
            break;
        case '*':
            result = exp.num1 * exp.num2;
            break;
        case '/':
            result = exp.num1 / exp.num2;
            break;
        default:
            printf("Invalid operator\n");
            return 0;
    }

    return result;
}

int main() {
    char str[] = "3 + 4 * 2 - 5 / 2";
    expression exp = parse(str);
    double result = evaluate(exp);
    printf("Result: %f\n", result);
    return 0;
}