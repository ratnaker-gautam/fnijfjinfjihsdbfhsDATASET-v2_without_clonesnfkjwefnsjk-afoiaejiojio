//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    char operator;
    float num1, num2, result;

    printf("Enter an operator (+, -, *, /, ^, %): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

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
                printf("Cannot divide by zero!\n");
            }
            else
            {
                result = num1 / num2;
            }
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Invalid operator.\n");
    }

    if (result != 0)
    {
        printf("The result is: %.2f\n", result);
    }

    return 0;
}