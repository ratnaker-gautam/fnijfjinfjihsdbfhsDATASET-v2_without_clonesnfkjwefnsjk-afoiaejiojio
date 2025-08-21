//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERANDS 100

void printMenu() {
    printf("\nScientific Calculator\n");
    printf("======================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Trigonometric Functions\n");
    printf("8. Logarithm\n");
    printf("9. Exit\n");
    printf("======================\n");
}

double addition(double a, double b) {
    return a + b;
}

double subtraction(double a, double b) {
    return a - b;
}

double multiplication(double a, double b) {
    return a * b;
}

double division(double a, double b) {
    if (b != 0) {
        return a / b;
    }
    printf("Error: Division by zero.\n");
    return 0; // Return 0 as a default value
}

double exponentiation(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    }
    printf("Error: Negative input for square root.\n");
    return 0; // Return 0 as a default value
}

void trigonometricFunctions() {
    double angle, result;
    int choice;

    printf("Choose Trigonometric Function:\n");
    printf("1. Sine\n");
    printf("2. Cosine\n");
    printf("3. Tangent\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert to radians

    switch (choice) {
        case 1:
            result = sin(angle);
            break;
        case 2:
            result = cos(angle);
            break;
        case 3:
            result = tan(angle);
            break;
        default:
            printf("Invalid choice.\n");
            return;
    }
    printf("Result: %.4lf\n", result);
}

double logarithm(double a) {
    if (a > 0) {
        return log(a);
    }
    printf("Error: Logarithm of non-positive number.\n");
    return 0; // Return 0 as a default value
}

int main() {
    int choice;
    double a, b, result;

    while (1) {
        printMenu();
        printf("Choose an operation (1-9): ");
        scanf("%d", &choice);

        if (choice == 9) {
            printf("Exiting the calculator.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = addition(a, b);
                printf("Result: %.4lf\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = subtraction(a, b);
                printf("Result: %.4lf\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = multiplication(a, b);
                printf("Result: %.4lf\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = division(a, b);
                printf("Result: %.4lf\n", result);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &a, &b);
                result = exponentiation(a, b);
                printf("Result: %.4lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &a);
                result = squareRoot(a);
                printf("Result: %.4lf\n", result);
                break;
            case 7:
                trigonometricFunctions();
                break;
            case 8:
                printf("Enter a number: ");
                scanf("%lf", &a);
                result = logarithm(a);
                printf("Result: %.4lf\n", result);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}