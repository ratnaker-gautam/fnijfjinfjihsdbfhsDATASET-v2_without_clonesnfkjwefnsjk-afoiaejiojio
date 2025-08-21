//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function declarations
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
double logarithm(double a);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
void calculate();

int main() {
    printf("Welcome to the Brave Scientific Calculator!\n\n");
    calculate();
    return 0;
}

void calculate() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        printf("Enter your choice (0 to exit): ");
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
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Cannot divide by zero!\n");
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 7:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter an angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 0:
                printf("Exiting the calculator. Have a brave day!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");

    } while (choice != 0);
}

void displayMenu() {
    printf("Please select an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm\n");
    printf("0. Exit\n");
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

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative number for square root!\n");
        return -1;
    }
    return sqrt(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number!\n");
        return -1;
    }
    return log(a);
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert degrees to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert degrees to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert degrees to radians
}