//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    double result;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->top = -1;
    calc->result = 0.0;
    calc->buffer[0] = '\0';
}

void calculator_push(Calculator *calc, char number) {
    if (calc->top == MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[++calc->top] = number;
}

double calculator_pop(Calculator *calc) {
    if (calc->top == -1) {
        return -1.0;
    }

    return (double)calc->buffer[calc->top--];
}

double calculator_eval(Calculator *calc) {
    double operand1, operand2, result;
    char operator;

    operand1 = calculator_pop(calc);
    operator = calculator_pop(calc);
    operand2 = calculator_pop(calc);

    switch (operator) {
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
            result = operand1 / operand2;
            break;
        default:
            result = -1.0;
    }

    calc->result = result;
    return result;
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    // Example usage
    calculator_push(&calc, '5');
    calculator_push(&calc, '2');
    calculator_push(&calc, '+');
    calculator_push(&calc, '3');
    calculator_push(&calc, '-');
    calculator_push(&calc, '4');
    calculator_push(&calc, '=');

    double result = calculator_eval(&calc);

    if (result != -1.0) {
        printf("The result is: %.2lf\n", result);
    } else {
        printf("Error: Invalid expression.\n");
    }

    return 0;
}