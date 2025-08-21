//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performOperation(int choice);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double logarithm(double value);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-8) or 0 to exit: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Thank you!\n");
            break;
        }

        if (choice < 1 || choice > 8) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        performOperation(choice);
    }
    return 0;
}

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (a^b)\n");
    printf("6. Logarithm (log10)\n");
    printf("7. Sine (sin)\n");
    printf("8. Cosine (cos)\n");
}

void performOperation(int choice) {
    double a, b, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = add(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = subtract(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = multiply(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            if (b == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                result = divide(a, b);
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
            if (a <= 0) {
                printf("Error: Logarithm of non-positive numbers is undefined.\n");
            } else {
                result = logarithm(a);
                printf("Result: %.2lf\n", result);
            }
            break;
        case 7:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a * (M_PI / 180.0)); // Convert degrees to radians
            printf("Result: %.2lf\n", result);
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a * (M_PI / 180.0)); // Convert degrees to radians
            printf("Result: %.2lf\n", result);
            break;
        default:
            printf("Invalid operation choice.\n");
            break;
    }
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

double logarithm(double value) {
    return log10(value);
}

double sine(double angle) {
    return sin(angle);
}

double cosine(double angle) {
    return cos(angle);
}

double tangent(double angle) {
    return tan(angle);
}