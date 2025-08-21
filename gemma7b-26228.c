//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the scientific calculator module
void scientific_calculator(double num1, double num2, char operator)
{
    double result = 0.0;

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
                printf("Error: division by zero is not allowed.\n");
            }
            else
            {
                result = num1 / num2;
            }
            break;
        case '^':
            result = pow(num1, num2);
            break;
        case '√':
            if (num1 < 0)
            {
                printf("Error: square root of a negative number is not allowed.\n");
            }
            else
            {
                result = sqrt(num1);
            }
            break;
        default:
            printf("Error: invalid operator.\n");
    }

    printf("The result is: %.2lf\n", result);
}

int main()
{
    double num1 = 0.0;
    double num2 = 0.0;
    char operator = '\0';

    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);

    printf("Enter an operator (+, -, *, /, ^, √): ");
    scanf(" %c", &operator);

    scientific_calculator(num1, num2, operator);

    return 0;
}