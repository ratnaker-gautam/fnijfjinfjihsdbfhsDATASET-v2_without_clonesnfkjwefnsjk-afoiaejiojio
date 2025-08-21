//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double value;
    char operator;
    struct Calculator* next;
} Calculator;

Calculator* calculator_new() {
    Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
    calculator->value = 0.0;
    calculator->operator = '\0';
    calculator->next = NULL;
    return calculator;
}

void calculator_append(Calculator* calculator, double value, char operator) {
    calculator->value = value;
    calculator->operator = operator;
    calculator->next = calculator_new();
}

double calculator_eval(Calculator* calculator) {
    double result = 0.0;
    switch (calculator->operator) {
        case '+':
            result = calculator->value + calculator_eval(calculator->next);
            break;
        case '-':
            result = calculator->value - calculator_eval(calculator->next);
            break;
        case '*':
            result = calculator->value * calculator_eval(calculator->next);
            break;
        case '/':
            result = calculator->value / calculator_eval(calculator->next);
            break;
        case '^':
            result = pow(calculator->value, calculator_eval(calculator->next));
            break;
        default:
            break;
    }
    return result;
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    double value;
    char operator;
    Calculator* calculator = calculator_new();

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression and append it to the calculator
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] >= 'a' && buffer[i] <= 'z') {
            value = buffer[i] - 'a' + 1;
            calculator_append(calculator, value, buffer[i]);
        } else if (buffer[i] >= '0' && buffer[i] <= '9') {
            value = buffer[i] - '0';
            calculator_append(calculator, value, '\0');
        } else if (buffer[i] == '+') {
            calculator_append(calculator, calculator_eval(calculator), '+');
        } else if (buffer[i] == '-') {
            calculator_append(calculator, calculator_eval(calculator), '-');
        } else if (buffer[i] == '*') {
            calculator_append(calculator, calculator_eval(calculator), '*');
        } else if (buffer[i] == '/') {
            calculator_append(calculator, calculator_eval(calculator), '/');
        } else if (buffer[i] == '^') {
            calculator_append(calculator, calculator_eval(calculator), '^');
        }
    }

    // Evaluate the expression
    double result = calculator_eval(calculator);

    // Print the result
    printf("The result is: %.2lf\n", result);

    return 0;
}