//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERANDS 10
#define MAX_EXPRESSIONS 20

// Structure to store an arithmetic expression
typedef struct {
    char op[2];   // Operator (e.g. +, -, *, /)
    int num1, num2; // Numerical values of the operands
} expression;

// Function to parse an arithmetic expression
expression parse_expression(char *str) {
    // Tokenize the input string into individual characters
    char *token = strtok(str, " ");

    // Initialize the expression structure with the first token
    expression exp;
    exp.op[0] = token[0];
    exp.num1 = atoi(token);

    // Parse the remaining tokens and update the expression structure
    while (token = strtok(NULL, " ")) {
        if (token[0] == '(') {
            // Parse an expression inside parentheses
            expression subexp = parse_expression(token + 1);
            exp.num2 = subexp.num1;
            exp.op[1] = subexp.op[0];
        } else {
            // Parse a numerical value
            exp.num2 = atoi(token);
        }
    }

    return exp;
}

// Function to evaluate an arithmetic expression
int evaluate(expression exp) {
    int result;

    // Handle the different operations
    switch (exp.op[0]) {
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
    // Test cases
    char test_cases[][20] = {"3 + 4", "2 * 5", "10 / 2", "4 - 2", "12 - 6", "8 / 4"};
    int i;

    // Initialize the expression structure
    expression exp;

    // Parse the test cases
    for (i = 0; i < sizeof(test_cases) / sizeof(test_cases[0]); i++) {
        exp = parse_expression(test_cases[i]);

        // Evaluate the expression
        int result = evaluate(exp);

        // Print the result
        printf("%d\n", result);
    }

    return 0;
}