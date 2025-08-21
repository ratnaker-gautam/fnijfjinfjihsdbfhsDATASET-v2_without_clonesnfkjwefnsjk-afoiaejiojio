//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void add();
void subtract();
void multiply();
void divide();
void exponentiate();

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Please select an option (1-6): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            while(getchar() != '\n'); // clear invalid input
            continue;
        }

        switch (choice) {
            case 1:
                add();
                break;
            case 2:
                subtract();
                break;
            case 3:
                multiply();
                break;
            case 4:
                divide();
                break;
            case 5:
                exponentiate();
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please select a number between 1 and 6.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n=== Simple Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Exit\n");
}

void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    while (scanf("%lf %lf", &a, &b) != 2) {
        printf("Invalid input. Please enter two valid numbers: ");
        while(getchar() != '\n'); // clear invalid input
    }
    printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    while (scanf("%lf %lf", &a, &b) != 2) {
        printf("Invalid input. Please enter two valid numbers: ");
        while(getchar() != '\n'); // clear invalid input
    }
    printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    while (scanf("%lf %lf", &a, &b) != 2) {
        printf("Invalid input. Please enter two valid numbers: ");
        while(getchar() != '\n'); // clear invalid input
    }
    printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers to divide: ");
    while (scanf("%lf %lf", &a, &b) != 2 || b == 0) {
        if(b == 0) {
            printf("Cannot divide by zero. Please enter a valid divisor: ");
        } else {
            printf("Invalid input. Please enter two valid numbers: ");
        }
        while(getchar() != '\n'); // clear invalid input
    }
    printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, a / b);
}

void exponentiate() {
    double base, exponent;
    printf("Enter the base and exponent: ");
    while (scanf("%lf %lf", &base, &exponent) != 2) {
        printf("Invalid input. Please enter two valid numbers for base and exponent: ");
        while(getchar() != '\n'); // clear invalid input
    }
    printf("Result: %.2lf ^ %.2lf = %.2lf\n", base, exponent, pow(base, exponent));
}