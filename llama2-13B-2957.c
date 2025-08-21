//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERAND 1024
#define MAX_EXPRESSION 4096

typedef struct expression {
    char operand1[MAX_OPERAND];
    char operand2[MAX_OPERAND];
    char operator[MAX_EXPRESSION];
} expression;

void evaluate(expression *exp);

int main() {
    srand(time(NULL));

    expression exp;

    printf("Enter an expression (e.g. 2 + 3 * 4): ");
    fgets(exp.operand1, MAX_OPERAND, stdin);
    exp.operand2[0] = '\0';

    printf("Enter another expression (e.g. 5 - 2): ");
    fgets(exp.operand2, MAX_OPERAND, stdin);

    printf("Enter an operator (+, -, *, /): ");
    fgets(exp.operator, MAX_EXPRESSION, stdin);

    evaluate(&exp);

    return 0;
}

void evaluate(expression *exp) {
    int result = 0;

    if (strcmp(exp->operator, "+") == 0) {
        result = atoi(exp->operand1) + atoi(exp->operand2);
    } else if (strcmp(exp->operator, "-") == 0) {
        result = atoi(exp->operand1) - atoi(exp->operand2);
    } else if (strcmp(exp->operator, "*") == 0) {
        result = atoi(exp->operand1) * atoi(exp->operand2);
    } else if (strcmp(exp->operator, "/") == 0) {
        result = atoi(exp->operand1) / atoi(exp->operand2);
    }

    printf("Result: %d\n", result);
}