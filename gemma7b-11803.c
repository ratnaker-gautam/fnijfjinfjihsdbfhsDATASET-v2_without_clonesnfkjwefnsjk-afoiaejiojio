//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359

void calculate(char operator, float num1, float num2)
{
    switch (operator)
    {
        case '+':
            printf("%f + %f = %f\n", num1, num2, num1 + num2);
            break;
        case '-':
            printf("%f - %f = %f\n", num1, num2, num1 - num2);
            break;
        case '*':
            printf("%f * %f = %f\n", num1, num2, num1 * num2);
            break;
        case '/':
            if (num2 == 0)
            {
                printf("Cannot divide by zero\n");
            }
            else
            {
                printf("%f / %f = %f\n", num1, num2, num1 / num2);
            }
            break;
        case '^':
            printf("%f ^ %f = %f\n", num1, num2, pow(num1, num2));
            break;
        default:
            printf("Invalid operator\n");
            break;
    }
}

int main()
{
    char operator;
    float num1, num2;

    printf("Enter an operator (+, -, *, /, ^): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

    calculate(operator, num1, num2);

    return 0;
}