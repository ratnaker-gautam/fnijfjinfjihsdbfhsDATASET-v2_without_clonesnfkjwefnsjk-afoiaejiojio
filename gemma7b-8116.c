//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int index;
    char operator;
    double result;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->index = 0;
    calc->operator = '\0';
    calc->result = 0.0;
}

void calculator_add(Calculator *calc, char operator, double num) {
    calc->buffer[calc->index++] = operator;
    calc->buffer[calc->index++] = num;
    calc->operator = operator;
    calc->result += num;
}

void calculator_subtract(Calculator *calc, char operator, double num) {
    calc->buffer[calc->index++] = operator;
    calc->buffer[calc->index++] = num;
    calc->operator = operator;
    calc->result -= num;
}

void calculator_multiply(Calculator *calc, char operator, double num) {
    calc->buffer[calc->index++] = operator;
    calc->buffer[calc->index++] = num;
    calc->operator = operator;
    calc->result *= num;
}

void calculator_divide(Calculator *calc, char operator, double num) {
    calc->buffer[calc->index++] = operator;
    calc->buffer[calc->index++] = num;
    calc->operator = operator;
    calc->result /= num;
}

double calculator_calculate(Calculator *calc) {
    switch (calc->operator) {
        case '+':
            return calc->result + calc->buffer[calc->index - 1];
        case '-':
            return calc->result - calc->buffer[calc->index - 1];
        case '*':
            return calc->result * calc->buffer[calc->index - 1];
        case '/':
            return calc->result / calc->buffer[calc->index - 1];
        default:
            return 0.0;
    }
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    // Example usage
    calculator_add(&calc, '+', 10.0);
    calculator_add(&calc, '+', 20.0);
    calculator_multiply(&calc, '*', 5.0);
    calculator_divide(&calc, '/', 2.0);

    double result = calculator_calculate(&calc);

    printf("The result is: %f\n", result);

    return 0;
}