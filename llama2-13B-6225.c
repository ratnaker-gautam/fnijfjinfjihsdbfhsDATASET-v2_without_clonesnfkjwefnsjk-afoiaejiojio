//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_OPERANDS 10
#define MAX_NUMBER 1000

typedef struct {
    char op;
    int num1;
    int num2;
} operation;

operation operations[MAX_OPERANDS];
int num_operations = 0;

void parse_expression(char *expression) {
    char *token;
    int i = 0;

    while ((token = strtok(expression, " +-*")) != NULL) {
        if (i >= MAX_OPERANDS) {
            printf("Too many operands! Expressions must have at most %d operands.\n", MAX_OPERANDS);
            return;
        }

        if (strcmp(token, "+") == 0) {
            operations[i].op = '+';
        } else if (strcmp(token, "-") == 0) {
            operations[i].op = '-';
        } else if (strcmp(token, "*") == 0) {
            operations[i].op = '*';
        } else if (strcmp(token, "/") == 0) {
            operations[i].op = '/';
        } else {
            printf("Invalid operator %s. Valid operators are +, -, *, /.\n", token);
            return;
        }

        operations[i].num1 = atoi(token);
        i++;
    }
}

int evaluate(void) {
    int result = 0;
    int i = 0;

    while (i < num_operations) {
        switch (operations[i].op) {
            case '+':
                result += operations[i].num1 + operations[i].num2;
                break;
            case '-':
                result -= operations[i].num1 - operations[i].num2;
                break;
            case '*':
                result *= operations[i].num1 * operations[i].num2;
                break;
            case '/':
                result /= operations[i].num1 / operations[i].num2;
                break;
            default:
                printf("Invalid operation %c. Valid operations are +, -, *, /.\n", operations[i].op);
                return 0;
        }
        i++;
    }

    return result;
}

int main(void) {
    srand(time(NULL));

    char expression[100];
    printf("Enter an arithmetic expression (e.g. 2+3*4-5): ");
    fgets(expression, 100, stdin);

    parse_expression(expression);

    printf("Evaluating expression...\n");
    int result = evaluate();
    printf("Result: %d\n", result);

    return 0;
}