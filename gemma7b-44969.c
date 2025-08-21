//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int state;
    double result;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->position = 0;
    calc->state = 0;
    calc->result = 0.0;
    calc->buffer[0] = '\0';
}

void calculator_append(Calculator *calc, char number) {
    if (calc->position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[calc->position++] = number;
    calc->buffer[calc->position] = '\0';
}

double calculator_calculate(Calculator *calc) {
    double result = 0.0;
    char operator = '\0';

    for (int i = 0; calc->buffer[i] != '\0'; i++) {
        if (isdigit(calc->buffer[i])) {
            result = result * 10 + calc->buffer[i] - '0';
        } else if (operator != '\0') {
            switch (operator) {
                case '+':
                    result += result;
                    break;
                case '-':
                    result -= result;
                    break;
                case '*':
                    result *= result;
                    break;
                case '/':
                    if (result == 0) {
                        return 0;
                    }
                    result /= result;
                    break;
            }

            operator = calc->buffer[i];
        }
    }

    calc->result = result;
    return result;
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    char input;
    printf("Enter an expression: ");

    while ((input = getchar()) != '\n') {
        calculator_append(&calc, input);
    }

    calculator_calculate(&calc);

    printf("The result is: %.2lf\n", calc.result);

    return 0;
}