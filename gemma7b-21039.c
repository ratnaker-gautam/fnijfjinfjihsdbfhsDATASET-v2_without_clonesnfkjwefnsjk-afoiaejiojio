//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void main()
{
    int num1, num2, operator, result;
    char ch;

    printf("Welcome to the Scientific Calculator!\n");
    printf("________________________\n");

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the operator (+, -, *, /): ");
    scanf(" %c", &ch);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    switch (ch)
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
                printf("Cannot divide by zero.\n");
            }
            else
            {
                result = num1 / num2;
            }
            break;
        default:
            printf("Invalid operator.\n");
    }

    if (result)
    {
        printf("The result is: %d\n", result);
    }

    printf("Thank you for using the Scientific Calculator!\n");
    printf("________________________\n");

    return 0;
}