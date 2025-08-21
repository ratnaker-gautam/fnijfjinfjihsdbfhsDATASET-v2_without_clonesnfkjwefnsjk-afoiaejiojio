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

Calculator calculate(char operator, double operand1, double operand2) {
    Calculator calc;
    calc.operator = operator;
    calc.operand1 = operand1;
    calc.operand2 = operand2;
    calc.result = 0;

    switch (operator) {
        case '+':
            calc.result = calc.operand1 + calc.operand2;
            break;
        case '-':
            calc.result = calc.operand1 - calc.operand2;
            break;
        case '*':
            calc.result = calc.operand1 * calc.operand2;
            break;
        case '/':
            if (calc.operand2 == 0) {
                printf("Error: division by zero is not allowed.\n");
                return calc;
            }
            calc.result = calc.operand1 / calc.operand2;
            break;
        case '^':
            calc.result = pow(calc.operand1, calc.operand2);
            break;
        default:
            printf("Error: invalid operator.\n");
            return calc;
    }

    return calc;
}

int main() {
    double num1, num2;
    char operator;

    printf("Enter an operator (+, -, *, /, ^): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);

    Calculator calc = calculate(operator, num1, num2);

    if (calc.result != 0) {
        printf("The result is: %.2lf\n", calc.result);
    } else {
        printf("Error: calculation failed.\n");
    }

    return 0;
}