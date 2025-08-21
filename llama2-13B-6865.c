//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERANDS 10
#define MAX_EXPRESSION_LENGTH 50

typedef struct {
    char operator;
    int operand1;
    int operand2;
} expression_t;

static void parse_expression(const char *expression, expression_t *exp) {
    char *token = strtok(expression, " ");
    exp->operator = *token;
    token = strtok(NULL, " ");
    exp->operand1 = atoi(token);
    token = strtok(NULL, " ");
    exp->operand2 = atoi(token);
}

static int evaluate(expression_t exp) {
    switch (exp.operator) {
        case '+':
            return exp.operand1 + exp.operand2;
        case '-':
            return exp.operand1 - exp.operand2;
        case '*':
            return exp.operand1 * exp.operand2;
        case '/':
            return exp.operand1 / exp.operand2;
        default:
            return -1;
    }
}

int main() {
    srand(time(NULL));
    int operands[MAX_OPERANDS];
    expression_t exp;

    for (int i = 0; i < MAX_OPERANDS; i++) {
        operands[i] = rand() % 10;
    }

    char expression[MAX_EXPRESSION_LENGTH];
    for (int i = 0; i < MAX_OPERANDS; i++) {
        snprintf(expression, sizeof(expression), "%c%d", i == 0 ? '+' : ',', operands[i]);
        parse_expression(expression, &exp);
        evaluate(exp);
        printf("%d\n", exp.operand1);
    }

    return 0;
}