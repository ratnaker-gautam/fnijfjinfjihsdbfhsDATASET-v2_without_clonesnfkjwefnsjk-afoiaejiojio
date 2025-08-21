//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void main()
{
    char op, num1, num2;
    int result, i, choice;

    printf("Welcome to the Scientific Calculator!\n");
    printf("------------------------\n");

    // Menu options
    printf("1. Basic Calculator\n");
    printf("2. Square Root Calculator\n");
    printf("3. Exponential Calculator\n");
    printf("Please select an option: ");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter two numbers: ");
            scanf("%c %c", &num1, &num2);
            op = '+';
            break;
        case 2:
            printf("Enter a number: ");
            scanf("%c", &num1);
            op = '√';
            break;
        case 3:
            printf("Enter a number and an exponent: ");
            scanf("%c %c", &num1, &num2);
            op = '^';
            break;
        default:
            printf("Invalid option.\n");
            return;
    }

    // Calculate the result
    switch (op)
    {
        case '+':
            result = num1 - num2;
            break;
        case '√':
            result = (int)sqrt(num1);
            break;
        case '^':
            result = num1 * num2;
            break;
        default:
            printf("Invalid operator.\n");
            return;
    }

    // Display the result
    printf("The result is: %d\n", result);

    return;
}