//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535

void calculator(double num1, double num2, char operator)
{
    double result = 0;

    switch (operator)
    {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if (num2 == 0)
            {
                printf("Cannot divide by zero\n");
                return;
            }
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Invalid operator\n");
            return;
    }

    printf("The result is: %.2lf\n", result);
}

int main()
{
    double num1, num2;
    char operator;

    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);

    printf("Enter an operator (+, -, *, /, ^): ");
    scanf(" %c", &operator);

    calculator(num1, num2, operator);

    return 0;
}