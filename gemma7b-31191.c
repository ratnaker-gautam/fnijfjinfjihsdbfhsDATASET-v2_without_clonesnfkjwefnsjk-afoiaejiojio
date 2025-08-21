//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: authentic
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
    Calculator* calculator = malloc(sizeof(Calculator));
    calculator->value = 0.0;
    calculator->operator = '\0';
    calculator->next = NULL;
    return calculator;
}

void calculator_add(Calculator* calculator, double value) {
    calculator->value += value;
}

void calculator_subtract(Calculator* calculator, double value) {
    calculator->value -= value;
}

void calculator_multiply(Calculator* calculator, double value) {
    calculator->value *= value;
}

void calculator_divide(Calculator* calculator, double value) {
    if (value == 0) {
        printf("Cannot divide by zero\n");
        return;
    }
    calculator->value /= value;
}

void calculator_square(Calculator* calculator) {
    calculator->value *= calculator->value;
}

void calculator_sqrt(Calculator* calculator) {
    if (calculator->value < 0) {
        printf("Cannot take the square root of a negative number\n");
        return;
    }
    calculator->value = sqrt(calculator->value);
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    Calculator* calculator = calculator_new();

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the expression and execute operations
    char* token = strtok(buffer, " ");
    while (token) {
        double value = atof(token);
        switch (*token) {
            case '+':
                calculator_add(calculator, value);
                break;
            case '-':
                calculator_subtract(calculator, value);
                break;
            case '*':
                calculator_multiply(calculator, value);
                break;
            case '/':
                calculator_divide(calculator, value);
                break;
            case '^':
                calculator_square(calculator);
                break;
            case '√':
                calculator_sqrt(calculator);
                break;
            default:
                printf("Invalid operator\n");
                return 1;
        }
        token = strtok(NULL, " ");
    }

    // Print the result
    printf("Result: %.2lf\n", calculator->value);

    return 0;
}