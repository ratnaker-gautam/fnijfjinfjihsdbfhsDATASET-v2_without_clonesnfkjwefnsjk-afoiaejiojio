//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void printMenu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Sine (sin)\n");
    printf("7. Cosine (cos)\n");
    printf("8. Tangent (tan)\n");
    printf("9. Logarithm (log)\n");
    printf("10. Exit\n");
    printf("============================\n");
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
        printf("Error: Division by zero!\n");
        return 0;
    }
}

double power(double base, double exp) {
    return pow(base, exp);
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

double logarithm(double value) {
    if (value > 0) {
        return log(value); // Natural logarithm
    } else {
        printf("Error: Logarithm of non-positive value!\n");
        return 0;
    }
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        printMenu();
        printf("Select an operation: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter a positive number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}