//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\n*************************************\n");
    printf("          Scientific Calculator       \n");
    printf("*************************************\n");
    printf("Please choose an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Trigonometric Functions\n");
    printf("   a. Sine\n");
    printf("   b. Cosine\n");
    printf("   c. Tangent\n");
    printf("8. Logarithm (base 10)\n");
    printf("9. Exit\n");
    printf("*************************************\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero is undefined!\n");
        return NAN; // Not a Number
    }
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double a) {
    if (a >= 0)
        return sqrt(a);
    else {
        printf("Error: Square root of negative number is undefined!\n");
        return NAN;
    }
}

double sine(double angle) {
    return sin(angle * M_PI / 180.0); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * M_PI / 180.0); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * M_PI / 180.0); // Convert to radians
}

double logarithm(double a) {
    if (a > 0)
        return log10(a);
    else {
        printf("Error: Logarithm of non-positive number is undefined!\n");
        return NAN;
    }
}

int main() {
    double num1, num2, result;
    int choice;

    do {
        display_menu();
        printf("Enter your choice (1-9): ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 5: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;

            case 6: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 7: // Trigonometric Functions
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Sine: %.2lf\n", sine(num1));
                printf("Cosine: %.2lf\n", cosine(num1));
                printf("Tangent: %.2lf\n", tangent(num1));
                break;

            case 8: // Logarithm
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;

            case 9: // Exit
                printf("Thank you for using the Scientific Calculator! Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 9);

    return 0;
}