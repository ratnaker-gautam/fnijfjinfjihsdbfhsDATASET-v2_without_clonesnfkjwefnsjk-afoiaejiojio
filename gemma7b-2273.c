//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    double result;
    char operator;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->position = 0;
    calc->result = 0.0;
    calc->operator = '\0';
}

void calculator_add(Calculator *calc, char num) {
    if (calc->position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[calc->position++] = num;
    calc->operator = '+';
}

void calculator_subtract(Calculator *calc, char num) {
    if (calc->position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[calc->position++] = num;
    calc->operator = '-';
}

void calculator_multiply(Calculator *calc, char num) {
    if (calc->position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[calc->position++] = num;
    calc->operator = '*';
}

void calculator_divide(Calculator *calc, char num) {
    if (calc->position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[calc->position++] = num;
    calc->operator = '/';
}

void calculator_equal(Calculator *calc) {
    double num1 = 0.0;
    double num2 = 0.0;

    for (int i = 0; i < calc->position; i++) {
        switch (calc->buffer[i]) {
            case '+':
                num1 = atof(calc->buffer[i - 1]) + num1;
                break;
            case '-':
                num1 = atof(calc->buffer[i - 1]) - num1;
                break;
            case '*':
                num1 = atof(calc->buffer[i - 1]) * num1;
                break;
            case '/':
                num1 = atof(calc->buffer[i - 1]) / num1;
                break;
            default:
                num2 = atof(calc->buffer[i]) * num2;
                break;
        }
    }

    calc->result = num1 + num2;
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    // Calculate 5 + 10 = 15
    calculator_add(&calc, '5');
    calculator_add(&calc, '1');
    calculator_add(&calc, '0');
    calculator_add(&calc, '+');
    calculator_add(&calc, '1');
    calculator_add(&calc, '0');
    calculator_equal(&calc);

    // Print the result
    printf("The result is: %.2lf", calc.result);

    return 0;
}