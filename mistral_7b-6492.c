//MISTRAL-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    char op;
    float num;
} StackElement;

#define MAX_STACK_SIZE 100
StackElement calculatorStack[MAX_STACK_SIZE];
int top = -1;

void push(char op, float num) {
    if (top >= MAX_STACK_SIZE - 1) {
        printf("Error: Stack Overflow\n");
        exit(EXIT_FAILURE);
    }
    calculatorStack[++top].op = op;
    calculatorStack[top].num = num;
}

float pop() {
    if (top < 0) {
        printf("Error: Stack Underflow\n");
        exit(EXIT_FAILURE);
    }
    return calculatorStack[top--].num;
}

void applyOperator(char op) {
    float b = pop();
    float a = pop();

    switch (op) {
        case '+':
            push(op, a + b);
            break;
        case '-':
            push(op, a - b);
            break;
        case '*':
            push(op, a * b);
            break;
        case '/':
            if (b == 0) {
                printf("Error: Division by Zero\n");
                exit(EXIT_FAILURE);
            }
            push(op, a / b);
            break;
        case '^':
            push(op, pow(a, b));
            break;
        default:
            printf("Error: Invalid Operator\n");
            exit(EXIT_FAILURE);
            break;
    }
}

void processExpression(char* expression) {
    int i = 0;
    float num;

    while (expression[i] != '\0') {
        if (isdigit(expression[i])) {
            num = strtof(&expression[i], NULL);
            push('0', num);
            i += strlen(&expression[i]) + 1;
        } else {
            applyOperator(expression[i]);
            i++;
        }
    }

    if (top != 0) {
        printf("Result: %f\n", pop());
    }
}

int main(int argc, char* argv[]) {
    char expression[100];

    if (argc != 2) {
        printf("Usage: %s <Expression>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    strcpy(expression, argv[1]);

    processExpression(expression);

    return EXIT_SUCCESS;
}

// Romeo: Performs calculations based on given operators.
void Romeo_calculate(char op, float a, float b) {
    switch (op) {
        case '+':
            Juliet_add(&a, &b);
            break;
        case '-':
            Juliet_subtract(&a, &b);
            break;
        case '*':
            Juliet_multiply(&a, &b);
            break;
        case '/':
            Juliet_divide(&a, &b);
            break;
        case '^':
            Juliet_exponentiate(&a, &b);
            break;
    }
}

// Juliet: Implements arithmetic operations.
void Juliet_add(float* a, float* b) {
    *a += *b;
}

void Juliet_subtract(float* a, float* b) {
    *a -= *b;
}

void Juliet_multiply(float* a, float* b) {
    *a *= *b;
}

void Juliet_divide(float* a, float* b) {
    *a /= *b;
}

void Juliet_exponentiate(float* a, float* b) {
    *a = pow(*a, *b);
}