//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void add(double a, double b);
void subtract(double a, double b);
void multiply(double a, double b);
void divide(double a, double b);
void power(double base, double exponent);
void squareRoot(double a);
void calculateFactorial(int n);
void sine(double angle);
void cosine(double angle);
void tangent(double angle);
double toRadians(double degree);

int main() {
    int choice;
    double num1, num2;
    
    do {
        displayMenu();
        printf("Enter your choice (1-9 to calculate, 0 to exit): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;
            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;
            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;
            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;
            case 5: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                power(num1, num2);
                break;
            case 6: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                squareRoot(num1);
                break;
            case 7: // Factorial
                printf("Enter a number: ");
                int factorialNum;
                scanf("%d", &factorialNum);
                calculateFactorial(factorialNum);
                break;
            case 8: // Trigonometric Functions
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                sine(num1);
                cosine(num1);
                tangent(num1);
                break;
            case 9: // Exit
                printf("Exiting the calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    } while (choice != 9);
    
    return 0;
}

void displayMenu() {
    printf("\n===== Scientific Calculator =====\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Factorial\n");
    printf("8. Trigonometric Functions (sin, cos, tan)\n");
    printf("9. Exit\n");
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
        printf("Error: Division by zero!\n");
    }
}

void power(double base, double exponent) {
    printf("Result: %.2lf\n", pow(base, exponent));
}

void squareRoot(double a) {
    if (a >= 0) {
        printf("Result: %.2lf\n", sqrt(a));
    } else {
        printf("Error: Negative input for square root!\n");
    }
}

void calculateFactorial(int n) {
    if (n < 0) {
        printf("Error: Factorial of a negative number is not defined!\n");
        return;
    }
    long long factorial = 1;
    for (int i = 1; i <= n; ++i) {
        factorial *= i;
    }
    printf("Result: %lld\n", factorial);
}

void sine(double angle) {
    double radians = toRadians(angle);
    printf("sin(%.2lf) = %.2lf\n", angle, sin(radians));
}

void cosine(double angle) {
    double radians = toRadians(angle);
    printf("cos(%.2lf) = %.2lf\n", angle, cos(radians));
}

void tangent(double angle) {
    double radians = toRadians(angle);
    printf("tan(%.2lf) = %.2lf\n", angle, tan(radians));
}

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}