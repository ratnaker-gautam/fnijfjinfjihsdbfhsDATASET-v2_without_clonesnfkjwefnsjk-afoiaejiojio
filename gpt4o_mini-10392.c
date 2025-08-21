//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\nSimple Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Exit\n");
    printf("Choose an operation (1-6): ");
}

double getValidatedInput() {
    double number;
    char term;

    while (1) {
        printf("Enter a number: ");
        if (scanf("%lf%c", &number, &term) != 2 || term != '\n') {
            printf("Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n'); // Clear the input buffer
        } else {
            break; // Valid number entered
        }
    }
    return number;
}

void addition() {
    double num1 = getValidatedInput();
    double num2 = getValidatedInput();
    printf("Result: %.2lf\n", num1 + num2);
}

void subtraction() {
    double num1 = getValidatedInput();
    double num2 = getValidatedInput();
    printf("Result: %.2lf\n", num1 - num2);
}

void multiplication() {
    double num1 = getValidatedInput();
    double num2 = getValidatedInput();
    printf("Result: %.2lf\n", num1 * num2);
}

void division() {
    double num1 = getValidatedInput();
    double num2 = getValidatedInput();

    if (num2 == 0) {
        printf("Error: Division by zero.\n");
    } else {
        printf("Result: %.2lf\n", num1 / num2);
    }
}

void exponentiation() {
    double base = getValidatedInput();
    double exponent = getValidatedInput();
    printf("Result: %.2lf\n", pow(base, exponent));
}

int main() {
    int choice;

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        switch (choice) {
            case 1:
                addition();
                break;
            case 2:
                subtraction();
                break;
            case 3:
                multiplication();
                break;
            case 4:
                division();
                break;
            case 5:
                exponentiation();
                break;
            case 6:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please select a number between 1 and 6.\n");
        }
    }

    return 0;
}