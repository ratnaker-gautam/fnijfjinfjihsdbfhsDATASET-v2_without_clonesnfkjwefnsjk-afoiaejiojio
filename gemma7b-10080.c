//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    double result;
} calculator;

void initialize_calculator(calculator *calc) {
    calc->top = -1;
    calc->result = 0.0;
    calc->buffer[0] = '\0';
}

void push_number(calculator *calc, double number) {
    if (calc->top >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[++calc->top] = number;
}

double pop_number(calculator *calc) {
    if (calc->top < 0) {
        return -1.0;
    }

    return (double)calc->buffer[calc->top--];
}

void calculate(calculator *calc) {
    double a, b, c;
    char operator;

    a = pop_number(calc);
    operator = calc->buffer[calc->top];
    b = pop_number(calc);

    switch (operator) {
        case '+':
            calc->result = a + b;
            break;
        case '-':
            calc->result = b - a;
            break;
        case '*':
            calc->result = a * b;
            break;
        case '/':
            if (b == 0) {
                return;
            }
            calc->result = a / b;
            break;
    }

    push_number(calc, calc->result);
}

int main() {
    calculator calc;

    initialize_calculator(&calc);

    printf("Enter an expression: ");
    fgets(calc.buffer, MAX_BUFFER_SIZE, stdin);

    calculate(&calc);

    printf("The result is: %.2lf\n", calc.result);

    return 0;
}