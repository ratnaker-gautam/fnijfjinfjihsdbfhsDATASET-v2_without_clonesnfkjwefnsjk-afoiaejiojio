//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num1, num2, choice;
    float result;

    printf("Welcome to the Cosmic Calculator!\n");
    printf("Please select an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = (float)num1 + (float)num2;
            printf("The result is: %.2f\n", result);
            break;

        case 2:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = (float)num1 - (float)num2;
            printf("The result is: %.2f\n", result);
            break;

        case 3:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = (float)num1 * (float)num2;
            printf("The result is: %.2f\n", result);
            break;

        case 4:
            printf("Enter two numbers: ");
            scanf("%d %d", &num1, &num2);
            result = (float)num1 / (float)num2;
            printf("The result is: %.2f\n", result);
            break;

        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}