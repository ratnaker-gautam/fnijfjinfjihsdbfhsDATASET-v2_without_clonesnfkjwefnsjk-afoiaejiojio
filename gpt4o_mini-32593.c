//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: grateful
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n*** Welcome to the Grateful Scientific Calculator ***\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (SQRT)\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Logarithm (log)\n");
    printf("9. Exit\n");
    printf("Please choose an operation (1-9): ");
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

double squareRoot(double x) {
    if (x < 0) {
        printf("Error! Square root of a negative number.\n");
        return 0;
    }
    return sqrt(x);
}

void trigonometricFunctions(double angle) {
    double radians = angle * (M_PI / 180.0);
    printf("sin(%.2f) = %.2f\n", angle, sin(radians));
    printf("cos(%.2f) = %.2f\n", angle, cos(radians));
    printf("tan(%.2f) = %.2f\n", angle, tan(radians));
}

double logarithm(double x) {
    if (x <= 0) {
        printf("Error! Logarithm of a non-positive number.\n");
        return 0;
    }
    return log(x);
}

int main() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                printf("Result: %.2f\n", result);
                break;

            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                trigonometricFunctions(num1);
                break;

            case 8:
                printf("Enter a number for logarithm: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (result != 0) {
                    printf("Result: %.2f\n", result);
                }
                break;

            case 9:
                printf("Thank you for using the Grateful Scientific Calculator! Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 9);

    return 0;
}