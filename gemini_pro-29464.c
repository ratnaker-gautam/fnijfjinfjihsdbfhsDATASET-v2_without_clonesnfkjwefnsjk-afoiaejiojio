//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get the user's input
int get_input(char *prompt) {
    int input;
    printf("%s", prompt);
    scanf("%d", &input);
    return input;
}

// Function to perform the selected operation
void perform_operation(int operation, int num1, int num2) {
    switch (operation) {
        case 1:
            // Addition
            printf("%d + %d = %d\n", num1, num2, num1 + num2);
            break;
        case 2:
            // Subtraction
            printf("%d - %d = %d\n", num1, num2, num1 - num2);
            break;
        case 3:
            // Multiplication
            printf("%d * %d = %d\n", num1, num2, num1 * num2);
            break;
        case 4:
            // Division
            if (num2 == 0) {
                printf("Division by zero is undefined.\n");
            } else {
                printf("%d / %d = %d\n", num1, num2, num1 / num2);
            }
            break;
        case 5:
            // Modulus
            printf("%d %% %d = %d\n", num1, num2, num1 % num2);
            break;
        case 6:
            // Power
            printf("%d ^ %d = %d\n", num1, num2, (int) pow(num1, num2));
            break;
        case 7:
            // Square root
            if (num1 < 0) {
                printf("Square root of a negative number is undefined.\n");
            } else {
                printf("sqrt(%d) = %.2f\n", num1, sqrt(num1));
            }
            break;
        case 8:
            // Sine
            printf("sin(%d) = %.2f\n", num1, sin(num1 * M_PI / 180));
            break;
        case 9:
            // Cosine
            printf("cos(%d) = %.2f\n", num1, cos(num1 * M_PI / 180));
            break;
        case 10:
            // Tangent
            printf("tan(%d) = %.2f\n", num1, tan(num1 * M_PI / 180));
            break;
        default:
            printf("Invalid operation selected.\n");
    }
}

// Main function
int main() {
    // Welcome message
    printf("Welcome to the Scientific Calculator!\n");

    // Get the user's input
    int num1 = get_input("Enter the first number: ");
    int num2 = get_input("Enter the second number: ");
    int operation = get_input("Enter the operation you want to perform (1-10): ");

    // Perform the selected operation
    perform_operation(operation, num1, num2);

    return 0;
}