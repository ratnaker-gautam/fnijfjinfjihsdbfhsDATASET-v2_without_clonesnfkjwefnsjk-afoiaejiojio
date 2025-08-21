//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

void main()
{
    float num1, num2, operator, result;
    char ch;

    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

    printf("Enter an operator (+, -, *, /): ");
    scanf(" %c", &ch);

    switch (ch)
    {
        case '+':
            operator = '+';
            result = num1 + num2;
            break;
        case '-':
            operator = '-';
            result = num1 - num2;
            break;
        case '*':
            operator = '*';
            result = num1 * num2;
            break;
        case '/':
            operator = '/';
            if (num2 == 0)
            {
                printf("Cannot divide by zero!\n");
            }
            else
            {
                result = num1 / num2;
            }
            break;
        default:
            printf("Invalid operator.\n");
            break;
    }

    if (result != 0)
    {
        printf("The result is: %.2f %c %.2f = %.2f\n", num1, operator, num2, result);
    }

    return 0;
}