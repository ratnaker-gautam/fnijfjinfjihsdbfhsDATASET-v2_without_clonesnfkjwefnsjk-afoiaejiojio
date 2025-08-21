//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NUM 100
#define MAX_OPERATIONS 10

typedef struct {
    char op[2];    /* Operation (e.g., +, -, *, /) */
    int num1, num2; /* Numerical values for the operation */
} operation_t;

typedef struct {
    operation_t ops[MAX_OPERATIONS];   /* Array of operations */
    int num_ops;        /* Number of operations */
} expression_t;

void parse_expression(expression_t *exp, char *str);
void evaluate(expression_t *exp);

int main() {
    expression_t exp;
    char str[100];

    printf("Enter an expression (e.g., 2+3*4): ");
    fgets(str, 100, stdin);

    parse_expression(&exp, str);
    evaluate(&exp);

    return 0;
}

void parse_expression(expression_t *exp, char *str) {
    char *ptr, *token;
    int i = 0;

    ptr = str;
    while ((token = strtok(ptr, " +-*/")) != NULL) {
        if (i >= MAX_OPERATIONS) {
            printf("Error: Too many operations in expression\n");
            return;
        }

        if (strcmp(token, "+") == 0) {
            exp->ops[i].op[0] = '+';
        } else if (strcmp(token, "-") == 0) {
            exp->ops[i].op[0] = '-';
        } else if (strcmp(token, "*") == 0) {
            exp->ops[i].op[0] = '*';
        } else if (strcmp(token, "/") == 0) {
            exp->ops[i].op[0] = '/';
        } else {
            printf("Error: Unknown operation in expression\n");
            return;
        }

        exp->ops[i].num1 = atoi(token + 1);
        i++;
    }

    exp->num_ops = i;
}

void evaluate(expression_t *exp) {
    int result = 0;
    int i = 0;

    for (i = 0; i < exp->num_ops; i++) {
        if (exp->ops[i].op[0] == '+') {
            result += exp->ops[i].num1 + exp->ops[i].num2;
        } else if (exp->ops[i].op[0] == '-') {
            result -= exp->ops[i].num1 - exp->ops[i].num2;
        } else if (exp->ops[i].op[0] == '*') {
            result *= exp->ops[i].num1 * exp->ops[i].num2;
        } else if (exp->ops[i].op[0] == '/') {
            result /= exp->ops[i].num1 / exp->ops[i].num2;
        }
    }

    printf("Result: %d\n", result);
}