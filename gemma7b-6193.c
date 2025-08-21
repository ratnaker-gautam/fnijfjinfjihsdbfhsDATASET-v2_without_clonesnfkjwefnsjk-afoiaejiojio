//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    double result;
} Calculator;

Calculator* calculator_init() {
    Calculator* calc = (Calculator*)malloc(sizeof(Calculator));
    calc->pos = 0;
    calc->result = 0.0;
    return calc;
}

void calculator_append(Calculator* calc, char ch) {
    if (calc->pos >= MAX_BUFFER_SIZE - 1) {
        return;
    }
    calc->buffer[calc->pos++] = ch;
}

double calculator_evaluate(Calculator* calc) {
    double result = 0.0;
    int i = 0;
    char* expr = calc->buffer;
    for (i = 0; expr[i] != '\0'; i++) {
        switch (expr[i]) {
            case '+':
                result += calculator_evaluate(calc) * 1.0;
                break;
            case '-':
                result -= calculator_evaluate(calc) * 1.0;
                break;
            case '*':
                result *= calculator_evaluate(calc) * 1.0;
                break;
            case '/':
                result /= calculator_evaluate(calc) * 1.0;
                break;
            case '^':
                result = pow(calculator_evaluate(calc), expr[i + 1] - '0') * 1.0;
                break;
            default:
                result = result * 10.0 + expr[i] - '0';
                break;
        }
    }
    calc->result = result;
    return result;
}

int main() {
    Calculator* calc = calculator_init();
    calculator_append(calc, '5');
    calculator_append(calc, '3');
    calculator_append(calc, '+');
    calculator_append(calc, '4');
    calculator_append(calc, '2');
    calculator_append(calc, '=');

    double result = calculator_evaluate(calc);

    printf("The result is: %.2lf\n", result);

    return 0;
}