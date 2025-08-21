//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a struct to represent a mathematical expression
struct expresion {
    char op; // operator (e.g. +, -, *, /)
    struct expresion *left, *right; // left and right operands
};

// Function to parse a mathematical expression
struct expresion *parse(char *str) {
    // Create a new expression struct
    struct expresion *expr = (struct expresion *)malloc(sizeof(struct expresion));

    // Parse the expression from the input string
    char *token;
    int i = 0;
    while ((token = strtok(str, " +-*/")) != NULL) {
        // Check for operator
        if (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/') {
            // Add the operator to the expression
            expr->op = token[0];
        } else {
            // Add the operand to the expression
            if (expr->left == NULL) {
                expr->left = (struct expresion *)malloc(sizeof(struct expresion));
            }
            expr->left->op = token[0];
            expr->left->right = NULL;
        }

        // Check for more operands
        if (i < strlen(str) - 1) {
            // Add the next operand to the expression
            if (expr->right == NULL) {
                expr->right = (struct expresion *)malloc(sizeof(struct expresion));
            }
            expr->right->op = token[0];
            expr->right->left = NULL;
        }
    }

    return expr;
}

// Function to evaluate a mathematical expression
double evaluate(struct expresion *expr) {
    double result = 0;

    // Evaluate the expression recursively
    if (expr->op == '+' || expr->op == '-') {
        result = evaluate(expr->left) + evaluate(expr->right);
    } else if (expr->op == '*' || expr->op == '/') {
        result = evaluate(expr->left) * evaluate(expr->right);
    } else {
        // Handle invalid expressions
        printf("Invalid expression: %c\n", expr->op);
        return 0;
    }

    return result;
}

int main() {
    // Test expressions
    struct expresion *expr1 = parse("2 + 3 * 4");
    struct expresion *expr2 = parse("5 - 2 / 3");

    // Evaluate the expressions
    double result1 = evaluate(expr1);
    double result2 = evaluate(expr2);

    // Print the results
    printf("Result of first expression: %f\n", result1);
    printf("Result of second expression: %f\n", result2);

    // Free the memory allocated for the expressions
    free(expr1);
    free(expr2);

    return 0;
}