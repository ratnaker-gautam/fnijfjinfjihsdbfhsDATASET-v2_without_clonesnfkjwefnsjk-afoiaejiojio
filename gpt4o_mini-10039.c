//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes for the various operations
void add(double a, double b);
void subtract(double a, double b);
void multiply(double a, double b);
void divide(double a, double b);
void power(double base, double exp);
void squareRoot(double a);
void displayMenu();

int main() {
    int choice;
    double num1, num2;

    printf("Welcome to the Visionary Scientific Calculator!\n");
    printf("A tool for the minds that seek to conquer the mathematical universe.\n");

    while (1) {
        displayMenu();
        printf("Enter your choice (1-8) or any other number to exit: ");
        if (scanf("%d", &choice) != 1) {
            printf("Exiting the calculator. Thank you for using it!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;

            case 2:
                printf("Enter two numbers to subtract: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;

            case 3:
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;

            case 4:
                printf("Enter two numbers to divide: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                power(num1, num2);
                break;

            case 6:
                printf("Enter a number to find the square root: ");
                scanf("%lf", &num1);
                squareRoot(num1);
                break;

            case 7:
                printf("Thank you for using the calculator. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void add(double a, double b) {
    printf("Result: %.2lf\n", a + b);
}

void subtract(double a, double b) {
    printf("Result: %.2lf\n", a - b);
}

void multiply(double a, double b) {
    printf("Result: %.2lf\n", a * b);
}

void divide(double a, double b) {
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero is not allowed.\n");
    }
}

void power(double base, double exp) {
    printf("Result: %.2lf\n", pow(base, exp));
}

void squareRoot(double a) {
    if (a < 0) {
        printf("Error: Square root of a negative number is not a real number.\n");
    } else {
        printf("Result: %.2lf\n", sqrt(a));
    }
}

void displayMenu() {
    printf("\n--- Operations Menu ---\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
    printf("-----------------------\n");
}