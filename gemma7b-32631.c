//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num1, num2, choice;

    printf("Welcome to the Scientific Calculator!\n");

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    printf("Choose an operation: \n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("The result is: %d\n", num1 + num2);
            break;
        case 2:
            printf("The result is: %d\n", num1 - num2);
            break;
        case 3:
            printf("The result is: %d\n", num1 * num2);
            break;
        case 4:
            if (num2 == 0)
            {
                printf("Cannot divide by zero.\n");
            }
            else
            {
                printf("The result is: %d\n", num1 / num2);
            }
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    printf("Thank you for using the Scientific Calculator!\n");

    return 0;
}