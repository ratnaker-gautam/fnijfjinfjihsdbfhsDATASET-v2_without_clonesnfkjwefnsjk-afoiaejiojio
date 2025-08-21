//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Mathematical Operations ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Exit\n");
    printf("Choose an option (1-6): ");
}

float add(float a, float b) {
    return a + b;
}

float subtract(float a, float b) {
    return a - b;
}

float multiply(float a, float b) {
    return a * b;
}

float divide(float a, float b) {
    if (b == 0) {
        printf("Error: Division by zero is not allowed.\n");
        exit(EXIT_FAILURE);
    }
    return a / b;
}

float exponentiate(float base, float exponent) {
    return pow(base, exponent);
}

int main() {
    int choice;
    float num1, num2, result;

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            while (getchar() != '\n'); // Clear the invalid input
            continue; // Restart the loop
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers to add: ");
                if (scanf("%f %f", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter valid numbers.\n");
                    while (getchar() != '\n');
                    continue;
                }
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 2:
                printf("Enter two numbers to subtract (first - second): ");
                if (scanf("%f %f", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter valid numbers.\n");
                    while (getchar() != '\n');
                    continue;
                }
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 3:
                printf("Enter two numbers to multiply: ");
                if (scanf("%f %f", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter valid numbers.\n");
                    while (getchar() != '\n');
                    continue;
                }
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 4:
                printf("Enter two numbers to divide (first / second): ");
                if (scanf("%f %f", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter valid numbers.\n");
                    while (getchar() != '\n');
                    continue;
                }
                result = divide(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 5:
                printf("Enter base and exponent: ");
                if (scanf("%f %f", &num1, &num2) != 2) {
                    printf("Invalid input. Please enter valid numbers.\n");
                    while (getchar() != '\n');
                    continue;
                }
                result = exponentiate(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(EXIT_SUCCESS);

            default:
                printf("Invalid choice. Please select a valid option (1-6).\n");
                break;
        }
    }

    return 0;
}