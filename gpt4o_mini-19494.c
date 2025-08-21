//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <math.h>

void display_menu() {
    printf("\nWelcome to the Scientific Calculator!\n");
    printf("Please choose an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Square Root (sqrt)\n");
    printf("6. Power (x^y)\n");
    printf("7. Exit\n");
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
        printf("Error: Division by zero!\n");
        return NAN;
    }
    return a / b;
}

double square_root(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root!\n");
        return NAN;
    }
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("\nEnter your choice (1-7): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                if (!isnan(result)) {
                    printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
                }
                break;

            case 5: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                if (!isnan(result)) {
                    printf("Result: sqrt(%.2lf) = %.2lf\n", num1, result);
                }
                break;

            case 6: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                break;

            case 7: // Exit
                printf("Exiting the calculator. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }
    return 0;
}