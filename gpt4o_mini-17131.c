//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Sine (sin)\n");
    printf("6. Cosine (cos)\n");
    printf("7. Tangent (tan)\n");
    printf("8. Exponentiation (x^y)\n");
    printf("9. Exit\n");
    printf("----------------------------\n");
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
        return 0;
    }
    return a / b;
}

double sine(double angle) {
    return sin(angle * PI / 180); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * PI / 180); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * PI / 180); // Convert to radians
}

double exponentiate(double base, double exponent) {
    return pow(base, exponent);
}

void performCalculation(int choice) {
    double a, b, result;
    switch (choice) {
        case 1: // Addition
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = add(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 2: // Subtraction
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = subtract(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 3: // Multiplication
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = multiply(a, b);
            printf("Result: %.2lf\n", result);
            break;
        case 4: // Division
            printf("Enter two numbers: ");
            scanf("%lf %lf", &a, &b);
            result = divide(a, b);
            if (b != 0)
                printf("Result: %.2lf\n", result);
            break;
        case 5: // Sine
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 6: // Cosine
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2lf\n", result);
            break;
        case 7: // Tangent
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2lf\n", result);
            break;
        case 8: // Exponentiation
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &a, &b);
            result = exponentiate(a, b);
            printf("Result: %.2lf\n", result);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Select an operation (1-9): ");
        scanf("%d", &choice);

        if (choice == 9) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
        performCalculation(choice);
    }

    return 0;
}