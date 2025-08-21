//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double value;
    char operator;
    struct Calculator* next;
} Calculator;

Calculator* createCalculator() {
    Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
    calculator->value = 0.0;
    calculator->operator = '\0';
    calculator->next = NULL;
    return calculator;
}

void addCalculator(Calculator* calculator, double value, char operator) {
    Calculator* newCalculator = createCalculator();
    newCalculator->value = value;
    newCalculator->operator = operator;
    newCalculator->next = calculator;
    calculator = newCalculator;
}

double evaluateExpression(Calculator* calculator) {
    double result = calculator->value;
    for (calculator = calculator->next; calculator; calculator = calculator->next) {
        switch (calculator->operator) {
            case '+':
                result += calculator->value;
                break;
            case '-':
                result -= calculator->value;
                break;
            case '*':
                result *= calculator->value;
                break;
            case '/':
                result /= calculator->value;
                break;
            case '^':
                result = pow(result, calculator->value);
                break;
            case '√':
                result = sqrt(result);
                break;
            default:
                break;
        }
    }
    return result;
}

int main() {
    Calculator* calculator = createCalculator();
    addCalculator(calculator, 5.0, '+');
    addCalculator(calculator, 10.0, '-');
    addCalculator(calculator, 2.0, '*');
    addCalculator(calculator, 3.0, '/');
    addCalculator(calculator, 4.0, '^');
    addCalculator(calculator, 6.0, '√');

    double result = evaluateExpression(calculator);
    printf("The result is: %f", result);

    return 0;
}