//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_OPERANDS 10
#define MAX_EXPR_LENGTH 100

// Structure to represent an expression
typedef struct {
    char *op1;  // First operand
    char *op2;  // Second operand
    char *res;  // Result
} expr_t;

// Function to parse an expression
void parse_expr(char *str, expr_t *expr) {
    char *token;
    int i = 0;

    // Tokenize the expression
    while ((token = strtok(str, " +-*/")) != NULL) {
        if (i >= MAX_OPERANDS) {
            printf("Too many operands in expression\n");
            exit(1);
        }

        if (token[0] == '(') {
            // Handle nested expressions
            expr_t *subexpr = malloc(sizeof(expr_t));
            parse_expr(token + 1, subexpr);
            expr->op1 = subexpr->op1;
            expr->op2 = subexpr->op2;
            expr->res = subexpr->res;
            free(subexpr);
        } else {
            // Add the token to the expression
            expr->op1[i] = token[0];
            expr->op2[i] = '\0';
            i++;
        }
    }
}

// Function to evaluate an expression
double evaluate(expr_t *expr) {
    double res = 0;

    // Evaluate the expression
    switch (expr->op1[0]) {
        case '+':
            res = atof(expr->op2) + atof(expr->res);
            break;
        case '-':
            res = atof(expr->op2) - atof(expr->res);
            break;
        case '*':
            res = atof(expr->op2) * atof(expr->res);
            break;
        case '/':
            res = atof(expr->op2) / atof(expr->res);
            break;
        default:
            printf("Invalid operator %c\n", expr->op1[0]);
            exit(1);
    }

    return res;
}

int main() {
    // Define the expressions to be evaluated
    char *exprs[] = {
        "3 + 4",
        "2 * 5",
        "10 - 2",
        "6 / 3",
        "(-3) * 2",
        "3 + (4 * 5)",
        "2 + (10 - 3)",
        "3 * (4 + 5)",
        "2 * (6 / 3)",
    };

    // Initialize the expression structure
    expr_t expr;

    // Loop through the expressions and evaluate them
    for (int i = 0; i < sizeof(exprs) / sizeof(exprs[0]); i++) {
        parse_expr(exprs[i], &expr);
        double res = evaluate(&expr);
        printf("%s = %f\n", expr.op1, res);
    }

    return 0;
}