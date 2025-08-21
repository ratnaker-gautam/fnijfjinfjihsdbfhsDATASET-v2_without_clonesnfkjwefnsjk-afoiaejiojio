//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359

typedef struct calculator {
    double memory;
    char operator;
    double operand;
} calculator;

calculator calculate(double num1, double num2, char operator) {
    calculator cal;
    cal.memory = 0;
    cal.operator = operator;
    cal.operand = num2;

    switch (operator) {
        case '+':
            cal.memory = num1 + num2;
            break;
        case '-':
            cal.memory = num1 - num2;
            break;
        case '*':
            cal.memory = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                printf("Error: Divide by zero is not allowed.\n");
                exit(1);
            }
            cal.memory = num1 / num2;
            break;
        case '^':
            cal.memory = pow(num1, num2);
            break;
        case '√':
            if (num1 < 0) {
                printf("Error: Square root of a negative number is not allowed.\n");
                exit(1);
            }
            cal.memory = sqrt(num1);
            break;
        default:
            printf("Error: Invalid operator.\n");
            exit(1);
    }

    return cal;
}

int main() {
    double num1, num2;
    char operator;

    printf("Welcome to the Future Calculator!\n");
    printf("Please enter the operator (+, -, *, /, ^, √): ");
    scanf("%c", &operator);

    printf("Please enter the first operand: ");
    scanf("%lf", &num1);

    printf("Please enter the second operand: ");
    scanf("%lf", &num2);

    calculator cal = calculate(num1, num2, operator);

    printf("The result is: %.2lf\n", cal.memory);

    return 0;
}