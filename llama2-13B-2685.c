//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to represent a mathematical expression
typedef struct {
    char op[2];  // operator (e.g. "+" or "-")
    double num1;  // first operand
    double num2;  // second operand
} Expression;

// Function to parse a mathematical expression and evaluate it
double evaluate(Expression *expr) {
    double result = 0;

    // Check for special cases (e.g. 2+2)
    if (strcmp(expr->op, "+") == 0) {
        result = expr->num1 + expr->num2;
    } else if (strcmp(expr->op, "-") == 0) {
        result = expr->num1 - expr->num2;
    } else if (strcmp(expr->op, "*") == 0) {
        result = expr->num1 * expr->num2;
    } else if (strcmp(expr->op, "/") == 0) {
        result = expr->num1 / expr->num2;
    } else {
        // Unknown operator, report an error
        printf("Error: Unknown operator %s\n", expr->op);
        return 0;
    }

    // Return the result of the evaluation
    return result;
}

int main() {
    // Create an array of expressions to parse
    Expression expressions[] = {
        {"2+2", 2, 2},
        {"3*4", 3, 4},
        {"5/2", 5, 2},
        {"2-1", 2, 1},
        {"4/3", 4, 3},
        {"3+1", 3, 1},
        {"2*3", 2, 3},
        {"4*5", 4, 5},
        {"2/3", 2, 3}
    };

    // Loop through the array of expressions and evaluate each one
    for (int i = 0; i < sizeof(expressions) / sizeof(expressions[0]); i++) {
        Expression *expr = &expressions[i];
        double result = evaluate(expr);
        printf("Expression %d: %s = %f\n", i, expr->op, result);
    }

    return 0;
}