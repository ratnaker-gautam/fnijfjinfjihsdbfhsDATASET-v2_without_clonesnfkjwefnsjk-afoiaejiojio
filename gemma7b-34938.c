//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main() {
    int choice;
    float num1, num2, result;

    // Display futuristic calculator interface
    printf("=====================================================\n");
    printf("   /\_/\n"
           "  / \_/\n"
           " _/)  ()_ \n"
           " |___)  /|\n");

    // Menu options
    printf("Please select an option:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Exponential\n");

    // Get user input
    scanf("Enter your choice: ", &choice);

    // Perform action based on user choice
    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 + num2;
            printf("The result is: %f\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 - num2;
            printf("The result is: %f\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 * num2;
            printf("The result is: %f\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%f %f", &num1, &num2);
            result = num1 / num2;
            printf("The result is: %f\n", result);
            break;
        case 5:
            printf("Enter a number: ");
            scanf("%f", &num1);
            result = sqrt(num1);
            printf("The square root is: %f\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%f", &num1);
            result = exp(num1);
            printf("The exponential is: %f\n", result);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    // Display futuristic calculator interface
    printf("=====================================================\n");
    printf("   /\_/\n"
           "  / \_/\n"
           " _/)  ()_ \n"
           " |___)  /|\n");

    return 0;
}