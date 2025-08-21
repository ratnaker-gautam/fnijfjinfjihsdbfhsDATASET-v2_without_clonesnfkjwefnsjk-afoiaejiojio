//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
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
    printf("---------------------------\n");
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
        fprintf(stderr, "Error: Division by zero.\n");
        return NAN; // Return Not-A-Number for division by zero
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        fprintf(stderr, "Error: Square root of negative number.\n");
        return NAN; // Return Not-A-Number for negative input
    }
    return sqrt(a);
}

double sine(double angle) {
    return sin(angle * M_PI / 180.0); // Angle in degrees
}

double cosine(double angle) {
    return cos(angle * M_PI / 180.0);
}

double tangent(double angle) {
    return tan(angle * M_PI / 180.0);
}

double logarithm(double a) {
    if (a <= 0) {
        fprintf(stderr, "Error: Logarithm of non-positive number.\n");
        return NAN; // Handle non-positive input
    }
    return log10(a);
}

double computeMultiple(double (*op)(double, double), int count) {
    double result;
    double value;

    printf("Enter the first value: ");
    scanf("%lf", &result);

    for (int i = 1; i < count; i++) {
        printf("Enter next value: ");
        scanf("%lf", &value);
        result = op(result, value);
    }
    return result;
}

int main() {
    int choice;
    double result;

    do {
        displayMenu();
        printf("Select operation: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                result = computeMultiple(add, 2);
                printf("Result: %.2lf\n", result);
                break;
            case 2: 
                result = computeMultiple(subtract, 2);
                printf("Result: %.2lf\n", result);
                break;
            case 3: 
                result = computeMultiple(multiply, 2);
                printf("Result: %.2lf\n", result);
                break;
            case 4: 
                result = computeMultiple(divide, 2);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 5: 
                printf("Enter base and exponent: ");
                double base, exponent;
                scanf("%lf %lf", &base, &exponent);
                result = power(base, exponent);
                printf("Result: %.2lf\n", result);
                break;
            case 6: 
                printf("Enter number: ");
                double number;
                scanf("%lf", &number);
                result = squareRoot(number);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 7: 
                printf("Enter angle in degrees: ");
                double angle;
                scanf("%lf", &angle);
                result = sine(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 8: 
                printf("Enter angle in degrees: ");
                scanf("%lf", &angle);
                result = cosine(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 9: 
                printf("Enter angle in degrees: ");
                scanf("%lf", &angle);
                result = tangent(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 10: 
                printf("Enter number: ");
                scanf("%lf", &number);
                result = logarithm(number);
                if (!isnan(result)) {
                    printf("Result: %.2lf\n", result);
                }
                break;
            case 0: 
                printf("Exiting...\n");
                break;
            default: 
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}