//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Prototypes
void add();
void subtract();
void multiply();
void divide();
void power();
void squareRoot();
void displayMenu();
void calculate();

int main() {
    printf("Welcome to the Curious C Scientific Calculator!\n");
    calculate();
    return 0;
}

void calculate() {
    int choice;

    while (1) {
        displayMenu();
        printf("Please enter your choice (1-7, 0 to exit): ");
        scanf("%d", &choice);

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
                power();
                break;
            case 6:
                squareRoot();
                break;
            case 0:
                printf("Exiting the calculator. Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void displayMenu() {
    printf("\n--- Curiously Simple Menu ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");
}

void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero is undefined!\n");
    }
}

void power() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void squareRoot() {
    double number;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &number);
    if (number >= 0) {
        printf("Result: %.2lf\n", sqrt(number));
    } else {
        printf("Error: Cannot compute the square root of a negative number!\n");
    }
}