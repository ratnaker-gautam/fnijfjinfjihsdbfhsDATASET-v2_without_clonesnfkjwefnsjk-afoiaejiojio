//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_EXPR_SIZE 1000

// Function to evaluate an expression
long double eval_expr(char *expr) {
    char *token;
    long double value = 0;
    int i = 0;
    while ((token = strtok(expr, " "))!= NULL) {
        if (i >= MAX_EXPR_SIZE) {
            printf("Error: Expression too long\n");
            exit(1);
        }
        if (strcmp(token, "+") == 0) {
            value += eval_expr(expr + strlen(token) + 1);
        } else if (strcmp(token, "-") == 0) {
            value -= eval_expr(expr + strlen(token) + 1);
        } else if (strcmp(token, "*") == 0) {
            value *= eval_expr(expr + strlen(token) + 1);
        } else if (strcmp(token, "/") == 0) {
            value /= eval_expr(expr + strlen(token) + 1);
        } else if (strcmp(token, "sin") == 0) {
            value = sin(eval_expr(expr + strlen(token) + 1));
        } else if (strcmp(token, "cos") == 0) {
            value = cos(eval_expr(expr + strlen(token) + 1));
        } else if (strcmp(token, "tan") == 0) {
            value = tan(eval_expr(expr + strlen(token) + 1));
        } else if (strcmp(token, "sqrt") == 0) {
            value = sqrt(eval_expr(expr + strlen(token) + 1));
        } else if (strcmp(token, "log") == 0) {
            value = log(eval_expr(expr + strlen(token) + 1));
        } else if (strcmp(token, "exp") == 0) {
            value = exp(eval_expr(expr + strlen(token) + 1));
        } else if (isdigit(token[0])) {
            value = atof(token);
        } else {
            printf("Error: Invalid token '%s'\n", token);
            exit(1);
        }
        i++;
    }
    return value;
}

int main() {
    char input[MAX_EXPR_SIZE];
    printf("Enter an expression: ");
    fgets(input, MAX_EXPR_SIZE, stdin);
    long double result = eval_expr(input);
    printf("Result: %Lf\n", result);
    return 0;
}