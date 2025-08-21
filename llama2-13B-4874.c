//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 100
#define MAX_OPER 5

// Define a struct to represent a mathematical expression
typedef struct {
    char op[2];  // Operator (e.g. +, -, x, /)
    int num1, num2;  // Numerical values
} expr_t;

// Function to evaluate an expression
int evaluate(expr_t *expr) {
    int res = 0;

    // Handle basic arithmetic operations
    if (strcmp(expr->op, "+") == 0) {
        res = expr->num1 + expr->num2;
    } else if (strcmp(expr->op, "-") == 0) {
        res = expr->num1 - expr->num2;
    } else if (strcmp(expr->op, "*") == 0) {
        res = expr->num1 * expr->num2;
    } else if (strcmp(expr->op, "/") == 0) {
        res = expr->num1 / expr->num2;
    }

    // Handle more complex expressions
    else if (strcmp(expr->op, "x") == 0) {
        res = pow(expr->num1, expr->num2);
    } else if (strcmp(expr->op, "**") == 0) {
        res = pow(expr->num1, expr->num2);
    }

    return res;
}

// Function to print the expression and its evaluation
void print_expr(expr_t *expr) {
    printf("Expression: %s = %d\n", expr->op, evaluate(expr));
}

int main() {
    // Define an array of expressions
    expr_t expressions[MAX_NUM] = {
        {"1 + 2", 3},
        {"3 x 4", 12},
        {"5 - 2", 3},
        {"2 ** 3", 8},
        {"4 / 2", 2},
        {"10 x 5", 50},
        {"2 + 2", 4},
        {"5 + 3", 8},
        {"10 - 3", 7},
        {"8 ** 2", 64},
    };

    // Print the expressions and their evaluations
    for (int i = 0; i < MAX_NUM; i++) {
        print_expr(&expressions[i]);
    }

    return 0;
}