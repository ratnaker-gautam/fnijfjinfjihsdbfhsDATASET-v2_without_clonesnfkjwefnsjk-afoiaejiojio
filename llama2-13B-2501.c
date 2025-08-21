//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Define a struct to represent a math expression
typedef struct {
    char op[2];   // Operator (e.g. "+" or "-")
    int num1;    // First number
    int num2;    // Second number
} math_expr_t;

// Function to evaluate a math expression
int evaluate(math_expr_t *expr) {
    int result = 0;

    // Evaluate the expression based on the operator and numbers
    switch (expr->op[0]) {
        case '+':
            result = expr->num1 + expr->num2;
            break;
        case '-':
            result = expr->num1 - expr->num2;
            break;
        case '*':
            result = expr->num1 * expr->num2;
            break;
        case '/':
            result = expr->num1 / expr->num2;
            break;
        default:
            result = -1; // invalid expression
    }

    return result;
}

// Function to parse a math expression from a string
math_expr_t *parse_expr(const char *str) {
    math_expr_t *expr = (math_expr_t *)malloc(sizeof(math_expr_t));
    char *token = NULL;
    int i = 0;

    // Parse the expression and fill in the struct
    while (isspace(str[i]) || str[i] == '-') {
        i++;
    }

    token = strtok(str + i, " \t\n");
    expr->op[0] = token[0];
    token = strtok(NULL, " \t\n");
    expr->num1 = atoi(token);

    i++; // Skip the space after the first number

    while (isspace(str[i]) || str[i] == '-') {
        i++;
    }

    token = strtok(str + i, " \t\n");
    expr->num2 = atoi(token);

    return expr;
}

int main() {
    srand(time(NULL));

    // Create a list of math expressions to evaluate
    math_expr_t *exprs[10];
    int i = 0;

    // Generate random math expressions and add them to the list
    while (i < 10) {
        char str[MAX_LENGTH];
        int len = rand() % (MAX_LENGTH - 1) + 1;
        for (int j = 0; j < len; j++) {
            str[j] = 'a' + rand() % 26;
        }
        str[len] = '\0';
        exprs[i] = parse_expr(str);
        i++;
    }

    // Evaluate each expression and print the result
    for (int i = 0; i < 10; i++) {
        int result = evaluate(exprs[i]);
        printf("%d\n", result);
    }

    return 0;
}