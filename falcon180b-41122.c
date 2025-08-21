//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_OPERANDS 10
#define MAX_RESULT_LEN 50

// Function to push an operand onto the stack
void push(double *stack, int *top, double operand) {
    if (*top >= MAX_OPERANDS - 1) {
        fprintf(stderr, "Stack overflow\n");
        exit(1);
    }
    *(stack + (*top)) = operand;
    (*top)++;
}

// Function to pop an operand from the stack
double pop(double *stack, int *top) {
    if (*top <= 0) {
        fprintf(stderr, "Stack underflow\n");
        exit(1);
    }
    double operand = *(stack + (*top - 1));
    (*top)--;
    return operand;
}

// Function to perform arithmetic operations
double operate(char operator, double a, double b) {
    switch (operator) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0) {
                fprintf(stderr, "Division by zero\n");
                exit(1);
            }
            return a / b;
        default:
            fprintf(stderr, "Invalid operator\n");
            exit(1);
    }
}

// Function to evaluate a mathematical expression
void evaluate_expression(char *expression) {
    int i = 0;
    double stack[MAX_OPERANDS];
    int top = 0;
    char *token;

    while ((token = strtok(expression, " "))!= NULL) {
        if (isdigit(token[0])) {
            push(stack, &top, atof(token));
        } else {
            double b = pop(stack, &top);
            double a = pop(stack, &top);
            char op = token[0];
            push(stack, &top, operate(op, a, b));
        }
    }

    printf("Result: %f\n", pop(stack, &top));
}

int main() {
    char input[MAX_RESULT_LEN];

    while (1) {
        printf("Enter a mathematical expression: ");
        fgets(input, MAX_RESULT_LEN, stdin);

        evaluate_expression(input);
    }

    return 0;
}