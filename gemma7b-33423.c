//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    char operator;
    float num1, num2, result;
    int choice;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Addition (+) \n");
    printf("2. Subtraction (-) \n");
    printf("3. Multiplication (*) \n");
    printf("4. Division (/)\n");
    printf("5. Square Root (√)\n");
    printf("6. Exponential (x^y)\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 + num2;
            printf("The result is: %.2f\n", result);
            break;

        case 2:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 - num2;
            printf("The result is: %.2f\n", result);
            break;

        case 3:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 * num2;
            printf("The result is: %.2f\n", result);
            break;

        case 4:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 / num2;
            printf("The result is: %.2f\n", result);
            break;

        case 5:
            printf("Enter a number: ");
            scanf("%f", &num1);
            result = sqrt(num1);
            printf("The result is: %.2f\n", result);
            break;

        case 6:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = pow(num1, num2);
            printf("The result is: %.2f\n", result);
            break;

        default:
            printf("Invalid choice.\n");
    }

    return;
}