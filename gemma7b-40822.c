//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535

typedef struct Calculator {
    char operator;
    double operand1;
    double operand2;
    double result;
} Calculator;

void calculate(Calculator *calc) {
    switch (calc->operator) {
        case '+':
            calc->result = calc->operand1 + calc->operand2;
            break;
        case '-':
            calc->result = calc->operand1 - calc->operand2;
            break;
        case '*':
            calc->result = calc->operand1 * calc->operand2;
            break;
        case '/':
            if (calc->operand2 == 0) {
                printf("Error: division by zero is not allowed");
                return;
            }
            calc->result = calc->operand1 / calc->operand2;
            break;
        case '√':
            calc->result = sqrt(calc->operand1);
            break;
        default:
            printf("Invalid operator");
            return;
    }
    calc->result = round(calc->result);
    printf("%lf", calc->result);
}

int main() {
    Calculator calc;
    calc.operator = '+';
    calc.operand1 = 10.5;
    calc.operand2 = 5.2;
    calculate(&calc);

    calc.operator = '*';
    calc.operand1 = 8.7;
    calc.operand2 = 2.3;
    calculate(&calc);

    calc.operator = '√';
    calc.operand1 = 16;
    calculate(&calc);

    return 0;
}