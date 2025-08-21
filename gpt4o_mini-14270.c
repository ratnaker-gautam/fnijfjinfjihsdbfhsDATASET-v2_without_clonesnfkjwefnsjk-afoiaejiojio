//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

void displayMenu() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Logarithm\n");
    printf("9. Complex Number Operations\n");
    printf("0. Exit\n");
}

double getReal() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    return number;
}

void performBasicOperations() {
    double num1 = getReal();
    double num2 = getReal();
    
    printf("Addition: %lf\n", num1 + num2);
    printf("Subtraction: %lf\n", num1 - num2);
    printf("Multiplication: %lf\n", num1 * num2);
    
    if (num2 != 0) {
        printf("Division: %lf\n", num1 / num2);
    } else {
        printf("Error: Division by zero!\n");
    }
}

void performSquareRoot() {
    double num = getReal();
    if (num < 0) {
        printf("Error: Cannot compute square root of a negative number!\n");
    } else {
        printf("Square Root: %lf\n", sqrt(num));
    }
}

void performPower() {
    double base = getReal();
    double exponent = getReal();
    printf("Power: %lf\n", pow(base, exponent));
}

void performTrigonometricFunctions() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180); // Convert to radians

    printf("sin: %lf\n", sin(angle));
    printf("cos: %lf\n", cos(angle));
    printf("tan: %lf\n", tan(angle));
}

void performLogarithm() {
    double num = getReal();
    if (num <= 0) {
        printf("Error: Logarithm of non-positive number is undefined.\n");
    } else {
        printf("Logarithm: %lf\n", log(num));
    }
}

void performComplexOperations() {
    double real1, imag1, real2, imag2;
    printf("Enter real and imaginary parts of first complex number (a + bi):\n");
    scanf("%lf %lf", &real1, &imag1);
    printf("Enter real and imaginary parts of second complex number (c + di):\n");
    scanf("%lf %lf", &real2, &imag2);

    double complex z1 = real1 + imag1 * I;
    double complex z2 = real2 + imag2 * I;

    printf("Addition: %.2f + %.2fi\n", creal(z1 + z2), cimag(z1 + z2));
    printf("Subtraction: %.2f + %.2fi\n", creal(z1 - z2), cimag(z1 - z2));
    printf("Multiplication: %.2f + %.2fi\n", creal(z1 * z2), cimag(z1 * z2));
    if (cabs(z2) != 0) {
        printf("Division: %.2f + %.2fi\n", creal(z1 / z2), cimag(z1 / z2));
    } else {
        printf("Error: Division by zero in complex numbers!\n");
    }
}

int main() {
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                performBasicOperations();
                break;
            case 2:
                performBasicOperations();
                break;
            case 3:
                performBasicOperations();
                break;
            case 4:
                performBasicOperations();
                break;
            case 5:
                performSquareRoot();
                break;
            case 6:
                performPower();
                break;
            case 7:
                performTrigonometricFunctions();
                break;
            case 8:
                performLogarithm();
                break;
            case 9:
                performComplexOperations();
                break;
            case 0:
                printf("Exiting the calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
        printf("\n");
    } while (choice != 0);

    return 0;
}