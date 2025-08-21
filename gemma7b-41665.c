//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int num1, num2;
    float result;
    char operator;

    printf("Welcome to the Sherlock Holmes Scientific Calculator!\n");
    printf("Please enter two numbers: ");

    scanf("%d %d", &num1, &num2);
    printf("Please select an operator (+, -, *, /, %): ");

    scanf(" %c", &operator);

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
                printf("Error: Cannot divide by zero.\n");
            }
            else
            {
                result = num1 / num2;
            }
            break;
        case '%':
            result = num1 % num2;
            break;
        default:
            printf("Invalid operator.\n");
    }

    if (result != -1)
    {
        printf("The result is: %.2f\n", result);
    }

    return 0;
}