//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    double result;
    double operand;
    char operator;
} Calculator;

Calculator* calculator_init() {
    Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
    calculator->position = 0;
    calculator->result = 0.0;
    calculator->operand = 0.0;
    calculator->operator = '\0';
    return calculator;
}

void calculator_add(Calculator* calculator) {
    calculator->operand = atof(calculator->buffer);
    calculator->operator = '+';
    calculator->result += calculator->operand;
}

void calculator_subtract(Calculator* calculator) {
    calculator->operand = atof(calculator->buffer);
    calculator->operator = '-';
    calculator->result -= calculator->operand;
}

void calculator_multiply(Calculator* calculator) {
    calculator->operand = atof(calculator->buffer);
    calculator->operator = '*';
    calculator->result *= calculator->operand;
}

void calculator_divide(Calculator* calculator) {
    calculator->operand = atof(calculator->buffer);
    calculator->operator = '/';
    calculator->result /= calculator->operand;
}

void calculator_square(Calculator* calculator) {
    calculator->operand = atof(calculator->buffer);
    calculator->operator = '^';
    calculator->result = pow(calculator->operand, 2);
}

void calculator_clear(Calculator* calculator) {
    calculator->position = 0;
    calculator->result = 0.0;
    calculator->operand = 0.0;
    calculator->operator = '\0';
}

int main() {
    Calculator* calculator = calculator_init();

    char input[MAX_BUFFER_SIZE];

    printf("Enter an expression: ");
    scanf("%s", input);

    for (int i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case ' ':
                calculator_clear(calculator);
                break;
            case '+':
                calculator_add(calculator);
                break;
            case '-':
                calculator_subtract(calculator);
                break;
            case '*':
                calculator_multiply(calculator);
                break;
            case '/':
                calculator_divide(calculator);
                break;
            case '^':
                calculator_square(calculator);
                break;
            default:
                calculator->buffer[calculator->position++] = input[i];
        }
    }

    printf("The result is: %.2lf\n", calculator->result);

    return 0;
}