//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performAddition();
void performSubtraction();
void performMultiplication();
void performDivision();
void performSquareRoot();
void performPower();
void performFactorial();
long factorial(int n);

int main() {
    int choice;
    
    while (1) {
        displayMenu();
        printf("Enter your choice (1-7 or 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                performAddition();
                break;
            case 2:
                performSubtraction();
                break;
            case 3:
                performMultiplication();
                break;
            case 4:
                performDivision();
                break;
            case 5:
                performSquareRoot();
                break;
            case 6:
                performPower();
                break;
            case 7:
                performFactorial();
                break;
            case 0:
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n--- Math Operations Menu ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Factorial\n");
    printf("0. Exit\n");
}

void performAddition() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

void performSubtraction() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

void performMultiplication() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

void performDivision() {
    double a, b;
    printf("Enter two numbers to divide (numerator denominator): ");
    scanf("%lf %lf", &a, &b);
    if (b != 0)
        printf("Result: %.2lf\n", a / b);
    else
        printf("Error: Division by zero is not allowed.\n");
}

void performSquareRoot() {
    double a;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &a);
    if (a >= 0)
        printf("Result: %.2lf\n", sqrt(a));
    else
        printf("Error: Cannot find the square root of a negative number.\n");
}

void performPower() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void performFactorial() {
    int n;
    printf("Enter a non-negative integer to find the factorial: ");
    scanf("%d", &n);
    if (n < 0)
        printf("Error: Factorial is not defined for negative numbers.\n");
    else
        printf("Result: %ld\n", factorial(n));
}

long factorial(int n) {
    if (n == 0 || n == 1) {
        return 1;
    }
    return n * factorial(n - 1);
}