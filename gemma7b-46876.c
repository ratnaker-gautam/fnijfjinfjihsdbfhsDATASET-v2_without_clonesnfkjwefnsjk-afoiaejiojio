//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main()
{
    char op;
    float num1, num2, result;
    int choice;

    // Display calculator menu
    printf("Welcome to the Scientific Calculator!\n");
    printf("Please select an option:\n");
    printf("1. Basic Calculator\n");
    printf("2. Trigonometric Calculator\n");
    printf("3. Logarithmic Calculator\n");
    printf("4. Exponential Calculator\n");

    // Get user input
    scanf("Enter your choice: ", &choice);

    // Perform calculations based on user choice
    switch (choice)
    {
        case 1:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            printf("The result is: %f\n", num1 + num2);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            printf("The result is: %f\n", sin(num1) * num2);
            break;
        case 3:
            printf("Enter a number: ");
            scanf("%f", &num1);
            printf("The result is: %f\n", log(num1));
            break;
        case 4:
            printf("Enter a number: ");
            scanf("%f", &num1);
            printf("The result is: %f\n", exp(num1));
            break;
        default:
            printf("Invalid input.\n");
    }

    return 0;
}