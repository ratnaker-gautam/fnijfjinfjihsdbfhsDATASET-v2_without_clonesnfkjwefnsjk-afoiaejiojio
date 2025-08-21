//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Welcome the user
    printf("Welcome to the Scientific Calculator!\n");

    // Initialize the variables
    int choice;
    float num1, num2, result;

    // Display the menu
    printf("What do you want to do?\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root\n");
    printf("6. Power\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");

    // Get the user's choice
    scanf("%d", &choice);

    // Perform the calculation
    switch (choice) {
        case 1:
            printf("Enter the first number: ");
            scanf("%f", &num1);
            printf("Enter the second number: ");
            scanf("%f", &num2);
            result = num1 + num2;
            printf("The result is: %f\n", result);
            break;
        case 2:
            printf("Enter the first number: ");
            scanf("%f", &num1);
            printf("Enter the second number: ");
            scanf("%f", &num2);
            result = num1 - num2;
            printf("The result is: %f\n", result);
            break;
        case 3:
            printf("Enter the first number: ");
            scanf("%f", &num1);
            printf("Enter the second number: ");
            scanf("%f", &num2);
            result = num1 * num2;
            printf("The result is: %f\n", result);
            break;
        case 4:
            printf("Enter the first number: ");
            scanf("%f", &num1);
            printf("Enter the second number: ");
            scanf("%f", &num2);
            result = num1 / num2;
            printf("The result is: %f\n", result);
            break;
        case 5:
            printf("Enter the number: ");
            scanf("%f", &num1);
            result = sqrt(num1);
            printf("The square root is: %f\n", result);
            break;
        case 6:
            printf("Enter the base: ");
            scanf("%f", &num1);
            printf("Enter the exponent: ");
            scanf("%f", &num2);
            result = pow(num1, num2);
            printf("The result is: %f\n", result);
            break;
        case 7:
            printf("Enter the angle in degrees: ");
            scanf("%f", &num1);
            result = sin(num1 * M_PI / 180);
            printf("The sine is: %f\n", result);
            break;
        case 8:
            printf("Enter the angle in degrees: ");
            scanf("%f", &num1);
            result = cos(num1 * M_PI / 180);
            printf("The cosine is: %f\n", result);
            break;
        case 9:
            printf("Enter the angle in degrees: ");
            scanf("%f", &num1);
            result = tan(num1 * M_PI / 180);
            printf("The tangent is: %f\n", result);
            break;
        case 10:
            printf("Thank you for using the Scientific Calculator!\n");
            exit(0);
        default:
            printf("Invalid choice\n");
    }

    // Return 0 to indicate that the program ran successfully
    return 0;
}