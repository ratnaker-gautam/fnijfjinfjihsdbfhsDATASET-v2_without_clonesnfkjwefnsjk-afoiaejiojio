//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("\n====================\n");
    printf(" SCIENTIFIC CALCULATOR ");
    printf("\n====================\n");
    printf(" 1. Addition (+)\n");
    printf(" 2. Subtraction (-)\n");
    printf(" 3. Multiplication (*)\n");
    printf(" 4. Division (/)\n");
    printf(" 5. Trigonometric Functions\n");
    printf("   - Sine (sin)\n");
    printf("   - Cosine (cos)\n");
    printf("   - Tangent (tan)\n");
    printf(" 6. Logarithm (log)\n");
    printf(" 7. Square Root (sqrt)\n");
    printf(" 8. Power (x^y)\n");
    printf(" 9. Exit\n");
    printf("====================\n");
}

double add(double x, double y) {
    return x + y;
}

double subtract(double x, double y) {
    return x - y;
}

double multiply(double x, double y) {
    return x * y;
}

double divide(double x, double y) {
    if (y == 0) {
        printf("Error! Division by zero.\n");
        return NAN;
    }
    return x / y;
}

double sine(double angle) {
    return sin(angle * M_PI / 180); // angle in degrees
}

double cosine(double angle) {
    return cos(angle * M_PI / 180); // angle in degrees
}

double tangent(double angle) {
    return tan(angle * M_PI / 180); // angle in degrees
}

double logarithm(double x) {
    if (x <= 0) {
        printf("Error! Logarithm of non-positive number.\n");
        return NAN;
    }
    return log(x);
}

double square_root(double x) {
    if (x < 0) {
        printf("Error! Square root of negative number.\n");
        return NAN;
    }
    return sqrt(x);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

int main() {
    int choice, exit = 0;
    double num1, num2;

    while (!exit) {
        display_menu();
        printf("Select an operation (1-9): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5: // Trigonometry
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("sin(%.2lf) = %.2lf\n", num1, sine(num1));
                printf("cos(%.2lf) = %.2lf\n", num1, cosine(num1));
                printf("tan(%.2lf) = %.2lf\n", num1, tangent(num1));
                break;
            case 6: // Logarithm
                printf("Enter a positive number: ");
                scanf("%lf", &num1);
                printf("log(%.2lf) = %.2lf\n", num1, logarithm(num1));
                break;
            case 7: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                printf("sqrt(%.2lf) = %.2lf\n", num1, square_root(num1));
                break;
            case 8: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 9: // Exit
                exit = 1;
                printf("Exiting the calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select from 1 to 9.\n");
        }
    }
    return 0;
}