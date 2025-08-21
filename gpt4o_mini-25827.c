//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double squareRoot(double value);
void clearInputBuffer();

// Entry point of the calculator
int main() {
    printf("💥 Welcome to the Shockingly Powerful C Scientific Calculator! 💥\n");

    while (1) {
        displayMenu();
        
        int choice;
        printf("\nEnter your choice (1-7, or 0 to exit): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("💨 Exiting... Thank you for using the Shockingly Powerful C Scientific Calculator! 💨\n");
            break;
        }

        double a, b;
        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &a, &b);
                printf("Result: %lf\n", add(a, b));
                break;
            case 2: // Subtraction
                printf("Enter two numbers to subtract: ");
                scanf("%lf %lf", &a, &b);
                printf("Result: %lf\n", subtract(a, b));
                break;
            case 3: // Multiplication
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &a, &b);
                printf("Result: %lf\n", multiply(a, b));
                break;
            case 4: // Division
                printf("Enter two numbers to divide: ");
                scanf("%lf %lf", &a, &b);
                if (b != 0) {
                    printf("Result: %lf\n", divide(a, b));
                } else {
                    printf("🚨 Error: Division by zero is not allowed! 🚨\n");
                }
                break;
            case 5: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &a, &b);
                printf("Result: %lf\n", power(a, b));
                break;
            case 6: // Square Root
                printf("Enter a number to find the square root: ");
                scanf("%lf", &a);
                if (a < 0) {
                    printf("🚨 Error: Cannot compute square root of a negative number! 🚨\n");
                } else {
                    printf("Result: %lf\n", squareRoot(a));
                }
                break;
            case 7: // Clear Input Buffer
                clearInputBuffer();
                printf("🗑️ Input buffer cleared! 🗑️\n");
                break;
            default:
                printf("🚫 Invalid choice! Please select again. 🚫\n");
        }
    }

    return 0;
}

// Functions Implementation

void displayMenu() {
    printf("\n😲 Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Clear Input Buffer\n");
    printf("0. Exit\n");
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double value) {
    return sqrt(value);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}