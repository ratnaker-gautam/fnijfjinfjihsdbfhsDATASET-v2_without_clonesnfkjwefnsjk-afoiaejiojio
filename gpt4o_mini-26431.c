//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double sqrtFunc(double a);
double logFunc(double a);
double sinFunc(double angle);
double cosFunc(double angle);
double tanFunc(double angle);

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-11) or 0 to exit: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers to add: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter two numbers to subtract: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter two numbers to multiply: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter two numbers to divide: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Division by zero.\n");
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number to find square root: ");
                scanf("%lf", &num1);
                if (num1 >= 0) {
                    result = sqrtFunc(num1);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Negative number.\n");
                }
                break;
            case 7:
                printf("Enter a number to find logarithm (base 10): ");
                scanf("%lf", &num1);
                if (num1 > 0) {
                    result = logFunc(num1);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Logarithm of non-positive number.\n");
                }
                break;
            case 8:
                printf("Enter an angle in degrees for sine function: ");
                scanf("%lf", &num1);
                result = sinFunc(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter an angle in degrees for cosine function: ");
                scanf("%lf", &num1);
                result = cosFunc(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Enter an angle in degrees for tangent function: ");
                scanf("%lf", &num1);
                result = tanFunc(num1);
                printf("Result: %.2lf\n", result);
                break;
            default:
                printf("Invalid choice! Please choose a valid option.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base 10)\n");
    printf("8. Sine (degrees)\n");
    printf("9. Cosine (degrees)\n");
    printf("10. Tangent (degrees)\n");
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
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double sqrtFunc(double a) {
    return sqrt(a);
}

double logFunc(double a) {
    return log10(a);
}

double sinFunc(double angle) {
    return sin(angle * (M_PI / 180)); // Convert degrees to radians
}

double cosFunc(double angle) {
    return cos(angle * (M_PI / 180)); // Convert degrees to radians
}

double tanFunc(double angle) {
    return tan(angle * (M_PI / 180)); // Convert degrees to radians
}