//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int num1, num2, choice;
    float result;

    // Artistic calculator banner
    printf("           /\n");
    printf("          |||||\n");
    printf("          \__) |\n");
    printf("-----------------------\n");

    // Get the first number
    printf("Enter the first number: ");
    scanf("%d", &num1);

    // Get the second number
    printf("Enter the second number: ");
    scanf("%d", &num2);

    // Choose the operation
    printf("Choose an operation (+, -, *, /, %): ");
    scanf("%d", &choice);

    // Perform the operation
    switch (choice)
    {
        case 1:
            result = (float)num1 + (float)num2;
            break;
        case 2:
            result = (float)num1 - (float)num2;
            break;
        case 3:
            result = (float)num1 * (float)num2;
            break;
        case 4:
            result = (float)num1 / (float)num2;
            break;
        case 5:
            result = pow((float)num1, (float)num2);
            break;
        default:
            printf("Invalid choice.\n");
            return;
    }

    // Display the result
    printf("The result is: %.2f\n", result);

    // Artistic calculator banner
    printf("           /\n");
    printf("          |||||\n");
    printf("          \__) |\n");
    printf("-----------------------\n");

    return;
}