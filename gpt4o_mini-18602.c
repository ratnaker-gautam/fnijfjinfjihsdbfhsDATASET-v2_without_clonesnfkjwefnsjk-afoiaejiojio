//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shape shifting
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void displayMenu() {
    printf("\n***************************************\n");
    printf("                Calculator             \n");
    printf("***************************************\n");
    printf("Select the operation you want:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Logarithm (base 10)\n");
    printf("9. Exit\n");
    printf("***************************************\n");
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
    if (b == 0) {
        printf("Error! Division by zero.\n");
        return NAN; // Not a Number
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error! Square root of negative number.\n");
        return NAN; // Not a Number
    }
    return sqrt(a);
}

double trigonometricFunction(double angle, char func) {
    switch (func) {
        case 's':
            return sin(angle * (M_PI / 180)); // Convert to radians
        case 'c':
            return cos(angle * (M_PI / 180)); // Convert to radians
        case 't':
            return tan(angle * (M_PI / 180)); // Convert to radians
        default:
            printf("Invalid function!\n");
            return NAN; // Not a Number
    }
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error! Logarithm of non-positive number.\n");
        return NAN; // Not a Number
    }
    return log10(a);
}

int main() {
    while (1) {
        displayMenu();
        int choice;
        printf("Enter your choice (1-9): ");
        scanf("%d", &choice);

        if (choice == 9) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        double a, b, result;

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = addition(a, b);
                printf("Result: %.2lf\n", result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = subtraction(a, b);
                printf("Result: %.2lf\n", result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = multiplication(a, b);
                printf("Result: %.2lf\n", result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &a, &b);
                result = division(a, b);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &a, &b);
                result = power(a, b);
                printf("Result: %.2lf\n", result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &a);
                result = squareRoot(a);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 7:
                printf("Select function (s for sin, c for cos, t for tan): ");
                char func;
                scanf(" %c", &func);
                printf("Enter angle in degrees: ");
                scanf("%lf", &a);
                result = trigonometricFunction(a, func);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 8:
                printf("Enter a number: ");
                scanf("%lf", &a);
                result = logarithm(a);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}