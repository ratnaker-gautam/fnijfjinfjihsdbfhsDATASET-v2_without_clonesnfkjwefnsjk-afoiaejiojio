//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef PROTECTED_CALCULATOR_H
#define PROTECTED_CALCULATOR_H

typedef struct Calculator {
    char operator;
    double operand;
} Calculator;

void calculate(Calculator *);

#endif

int main()
{
    Calculator calculator;
    calculator.operator = '+';
    calculator.operand = 10.5;
    calculate(&calculator);
    printf("The result is: %.2lf", calculator.operand);

    return 0;
}

void calculate(Calculator *calculator)
{
    switch (calculator->operator)
    {
        case '+':
            calculator->operand += 5.0;
            break;
        case '-':
            calculator->operand -= 5.0;
            break;
        case '*':
            calculator->operand *= 5.0;
            break;
        case '/':
            if (calculator->operand == 0)
            {
                printf("Cannot divide by zero");
            }
            else
            {
                calculator->operand /= 5.0;
            }
            break;
        default:
            printf("Invalid operator");
    }
}