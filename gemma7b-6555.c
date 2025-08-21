//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    double result;
    double operand;
    char operator;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->position = 0;
    calc->result = 0.0;
    calc->operand = 0.0;
    calc->operator = '\0';
}

void calculator_add(Calculator *calc, double value) {
    calc->buffer[calc->position++] = value;
    calc->operand = value;
    calc->operator = '+';
}

void calculator_subtract(Calculator *calc, double value) {
    calc->buffer[calc->position++] = value;
    calc->operand = value;
    calc->operator = '-';
}

void calculator_multiply(Calculator *calc, double value) {
    calc->buffer[calc->position++] = value;
    calc->operand = value;
    calc->operator = '*';
}

void calculator_divide(Calculator *calc, double value) {
    calc->buffer[calc->position++] = value;
    calc->operand = value;
    calc->operator = '/';
}

double calculator_calculate(Calculator *calc) {
    double result = 0.0;
    switch (calc->operator) {
        case '+':
            result = calc->operand + calc->result;
            break;
        case '-':
            result = calc->operand - calc->result;
            break;
        case '*':
            result = calc->operand * calc->result;
            break;
        case '/':
            result = calc->operand / calc->result;
            break;
    }
    calc->result = result;
    return result;
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    // Calculate 5 + 10 = 15
    calculator_add(&calc, 5);
    calculator_add(&calc, 10);
    calculator_calculate(&calc);
    printf("The result is: %.2lf\n", calc.result);

    // Calculate 10 - 2 = 8
    calculator_subtract(&calc, 2);
    calculator_calculate(&calc);
    printf("The result is: %.2lf\n", calc.result);

    // Calculate 8 * 2 = 16
    calculator_multiply(&calc, 2);
    calculator_calculate(&calc);
    printf("The result is: %.2lf\n", calc.result);

    // Calculate 16 / 2 = 8
    calculator_divide(&calc, 2);
    calculator_calculate(&calc);
    printf("The result is: %.2lf\n", calc.result);

    return 0;
}