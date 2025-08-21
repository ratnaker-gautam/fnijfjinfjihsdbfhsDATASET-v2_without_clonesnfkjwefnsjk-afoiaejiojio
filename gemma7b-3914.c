//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double accumulator;
    double operand;
    char operator;
    char buffer[MAX_BUFFER_SIZE];
    int index;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->accumulator = 0.0;
    calc->operand = 0.0;
    calc->operator = '\0';
    calc->index = 0;
    calc->buffer[0] = '\0';
}

void calculator_add(Calculator *calc) {
    calc->buffer[calc->index++] = '+';
    calc->operand = calc->accumulator;
    calc->accumulator = 0.0;
}

void calculator_subtract(Calculator *calc) {
    calc->buffer[calc->index++] = '-';
    calc->operand = calc->accumulator;
    calc->accumulator = 0.0;
}

void calculator_multiply(Calculator *calc) {
    calc->buffer[calc->index++] = '*';
    calc->operand = calc->accumulator;
    calc->accumulator = 0.0;
}

void calculator_divide(Calculator *calc) {
    calc->buffer[calc->index++] = '/';
    calc->operand = calc->accumulator;
    calc->accumulator = 0.0;
}

void calculator_equal(Calculator *calc) {
    calc->buffer[calc->index++] = '=';
    double result = calc->operand + calc->accumulator;
    calc->accumulator = result;
    printf("%f\n", calc->accumulator);
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    char input;
    double num;

    printf("Enter an expression: ");

    // Get the input expression
    input = getchar();

    // Loop until the end of the expression is reached
    while (input != '=') {
        // Check if the input is a number
        if (input >= '0' && input <= '9') {
            // Convert the input to a number
            num = input - '0';

            // Add the number to the accumulator
            calc.accumulator += num;
        } else {
            // Store the operator
            calc.operator = input;

            // Increment the index
            calc.index++;
        }

        // Get the next input character
        input = getchar();
    }

    // Calculate the result
    calculator_equal(&calc);

    return 0;
}