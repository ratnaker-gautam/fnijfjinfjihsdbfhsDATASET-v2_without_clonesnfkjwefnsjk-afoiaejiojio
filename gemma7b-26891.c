//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    int state;
    double result;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->top = -1;
    calc->state = 0;
    calc->result = 0.0;
}

void calculator_push(Calculator *calc, char token) {
    if (calc->top == MAX_BUFFER_SIZE - 1) {
        printf("Error: buffer overflow\n");
        exit(1);
    }
    calc->buffer[++calc->top] = token;
}

void calculator_pop(Calculator *calc) {
    if (calc->top == -1) {
        printf("Error: stack underflow\n");
        exit(1);
    }
    calc->top--;
}

void calculator_operator(Calculator *calc, char operator) {
    switch (operator) {
        case '+':
            calculator_push(calc, '+');
            break;
        case '-':
            calculator_push(calc, '-');
            break;
        case '*':
            calculator_push(calc, '*');
            break;
        case '/':
            calculator_push(calc, '/');
            break;
        default:
            printf("Error: invalid operator\n");
            exit(1);
    }
}

void calculator_equals(Calculator *calc) {
    double num1, num2;
    char operator;

    if (calc->top < 2) {
        printf("Error: insufficient operands\n");
        exit(1);
    }

    num1 = atof(calc->buffer[calc->top - 1]);
    num2 = atof(calc->buffer[calc->top]);
    operator = calc->buffer[calc->top - 2];

    switch (operator) {
        case '+':
            calc->result = num1 + num2;
            break;
        case '-':
            calc->result = num1 - num2;
            break;
        case '*':
            calc->result = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: division by zero\n");
                exit(1);
            }
            calc->result = num1 / num2;
            break;
        default:
            printf("Error: invalid operator\n");
            exit(1);
    }

    calculator_pop(calc);
    calculator_pop(calc);

    printf("Result: %.2lf\n", calc->result);
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    // Calculate 5 + 10 = 15
    calculator_push(&calc, '5');
    calculator_push(&calc, '+');
    calculator_push(&calc, '10');
    calculator_equals(&calc);

    // Calculate 10 - 2 = 8
    calculator_push(&calc, '10');
    calculator_push(&calc, '-');
    calculator_push(&calc, '2');
    calculator_equals(&calc);

    // Calculate 8 * 3 = 24
    calculator_push(&calc, '8');
    calculator_push(&calc, '*');
    calculator_push(&calc, '3');
    calculator_equals(&calc);

    // Calculate 24 / 4 = 6
    calculator_push(&calc, '24');
    calculator_push(&calc, '/');
    calculator_push(&calc, '4');
    calculator_equals(&calc);

    return 0;
}