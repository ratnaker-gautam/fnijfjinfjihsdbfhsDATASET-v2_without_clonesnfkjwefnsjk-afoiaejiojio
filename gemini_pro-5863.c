//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STACK_SIZE 100

typedef struct {
    double value;
    char *operator;
} stack_item;

stack_item stack[MAX_STACK_SIZE];
int stack_top = 0;

void push(double value, char *operator) {
    if (stack_top == MAX_STACK_SIZE) {
        printf("Error: stack overflow\n");
        exit(1);
    }
    stack[stack_top].value = value;
    stack[stack_top].operator = operator;
    stack_top++;
}

double pop() {
    if (stack_top == 0) {
        printf("Error: stack underflow\n");
        exit(1);
    }
    stack_top--;
    return stack[stack_top].value;
}

double evaluate(char *expression) {
    for (char *c = expression; *c != '\0'; c++) {
        if (*c >= '0' && *c <= '9') {
            push(atof(c), NULL);
        } else {
            double operand2 = pop();
            double operand1 = pop();
            double result;
            switch (*c) {
                case '+':
                    result = operand1 + operand2;
                    break;
                case '-':
                    result = operand1 - operand2;
                    break;
                case '*':
                    result = operand1 * operand2;
                    break;
                case '/':
                    if (operand2 == 0) {
                        printf("Error: division by zero\n");
                        exit(1);
                    }
                    result = operand1 / operand2;
                    break;
                case '^':
                    result = pow(operand1, operand2);
                    break;
                case '%':
                    if (operand2 == 0) {
                        printf("Error: modulo by zero\n");
                        exit(1);
                    }
                    result = fmod(operand1, operand2);
                    break;
                default:
                    printf("Error: invalid operator '%c'\n", *c);
                    exit(1);
            }
            push(result, NULL);
        }
    }
    return pop();
}

int main() {
    char expression[] = "( 1 + 2 ) * ( 3 - 4 )";
    double result = evaluate(expression);
    printf("Result: %f\n", result);
    return 0;
}