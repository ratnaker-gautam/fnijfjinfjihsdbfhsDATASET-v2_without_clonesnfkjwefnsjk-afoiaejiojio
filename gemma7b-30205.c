//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char operator;
    float num1, num2;

    // Get the operator
    printf("Enter an operator (+, -, *, /): ");
    scanf("%c", &operator);

    // Get the first number
    printf("Enter the first number: ");
    scanf("%f", &num1);

    // Get the second number
    printf("Enter the second number: ");
    scanf("%f", &num2);

    // Perform the calculation
    switch (operator)
    {
        case '+':
            printf("The result is: %.2f", num1 + num2);
            break;
        case '-':
            printf("The result is: %.2f", num1 - num2);
            break;
        case '*':
            printf("The result is: %.2f", num1 * num2);
            break;
        case '/':
            if (num2 == 0)
            {
                printf("Cannot divide by zero");
            }
            else
            {
                printf("The result is: %.2f", num1 / num2);
            }
            break;
        default:
            printf("Invalid operator");
    }

    // Print the result
    printf("\n");
    return 0;
}