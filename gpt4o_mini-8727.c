//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n===================================\n");
    printf("       SCIENTIFIC CALCULATOR       \n");
    printf("===================================\n");
    printf("Select an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
    printf("9. Tangent (tan)\n");
    printf("10. Logarithm (log)\n");
    printf("11. Exit\n");
    printf("===================================\n");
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
    if (b == 0) {
        printf("Error! Division by zero.\n");
        return 0;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error! Square root of negative number.\n");
        return -1;
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * M_PI / 180); // Convert degrees to radians
}

double tangent(double angle) {
    return tan(angle * M_PI / 180); // Convert degrees to radians
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error! Logarithm of non-positive number.\n");
        return -1;
    }
    return log(a);
}

int main() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        printf("Enter your choice (1-11): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                printf("Result: √%.2lf = %.2lf\n", num1, result);
                break;

            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: sin(%.2lf°) = %.2lf\n", num1, result);
                break;

            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: cos(%.2lf°) = %.2lf\n", num1, result);
                break;

            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: tan(%.2lf°) = %.2lf\n", num1, result);
                break;

            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (result != -1) {
                    printf("Result: log(%.2lf) = %.2lf\n", num1, result);
                }
                break;

            case 11:
                printf("Exiting the calculator. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please select a number between 1 and 11.\n");
        }
    } while (choice != 11);

    return 0;
}