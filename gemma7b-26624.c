//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int choice, num1, num2, operator, result;
    char symbol;

    // Display calculator interface
    printf("-------------------------------------------------------\n");
    printf("  /----------------------------------------------------\n");
    printf(" | Scientific Calculator v1.0 |                           |\n");
    printf("  \----------------------------------------------------\n");
    printf("-------------------------------------------------------\n");

    // Get user input
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Select operator based on user choice
    switch (choice)
    {
        case 1:
            symbol = '+';
            operator = 1;
            break;
        case 2:
            symbol = '-';
            operator = 2;
            break;
        case 3:
            symbol = '*';
            operator = 3;
            break;
        case 4:
            symbol = '/';
            operator = 4;
            break;
        case 5:
            symbol = '^';
            operator = 5;
            break;
        case 6:
            symbol = '√';
            operator = 6;
            break;
        case 7:
            symbol = 'π';
            operator = 7;
            break;
        default:
            printf("Invalid input. Please try again.\n");
            return 1;
    }

    // Get first number
    printf("Enter the first number: ");
    scanf("%d", &num1);

    // Get second number
    printf("Enter the second number: ");
    scanf("%d", &num2);

    // Perform operation
    switch (operator)
    {
        case 1:
            result = num1 + num2;
            break;
        case 2:
            result = num1 - num2;
            break;
        case 3:
            result = num1 * num2;
            break;
        case 4:
            result = num1 / num2;
            break;
        case 5:
            result = pow(num1, num2);
            break;
        case 6:
            result = sqrt(num1);
            break;
        case 7:
            result = M_PI * num1;
            break;
        default:
            printf("Invalid operator. Please try again.\n");
            return 1;
    }

    // Display the result
    printf("The result is: %.2lf %c %d\n", result, symbol, num2);

    return 0;
}