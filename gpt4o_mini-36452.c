//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: rigorous
#include <stdio.h>
#include <math.h>

void display_menu() {
    printf("\nWelcome to the Scientific Calculator\n");
    printf("Please select an option from the menu below:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (base 10)\n");
    printf("11. Natural Logarithm (base e)\n");
    printf("12. Exit\n");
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
    if (b != 0)
        return a / b;
    else {
        printf("Error: Division by zero!\n");
        return -1; // Return an error indicator
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double x) {
    if (x >= 0)
        return sqrt(x);
    else {
        printf("Error: Negative input for square root!\n");
        return -1; // Return an error indicator
    }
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

double logarithm(double x) {
    if (x > 0)
        return log10(x);
    else {
        printf("Error: Logarithm of non-positive number!\n");
        return -1; // Return an error indicator
    }
}

double natural_logarithm(double x) {
    if (x > 0)
        return log(x);
    else {
        printf("Error: Natural logarithm of non-positive number!\n");
        return -1; // Return an error indicator
    }
}

int main() {
    int choice;
    double num1, num2, result;
    double angle;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Addition
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2: // Subtraction
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3: // Multiplication
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4: // Division
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                if (result != -1)
                    printf("Result: %.2lf\n", result);
                break;
            case 5: // Power
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6: // Square Root
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                if (result != -1)
                    printf("Result: %.2lf\n", result);
                break;
            case 7: // Sine
                printf("Enter angle in radians: ");
                scanf("%lf", &angle);
                result = sine(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 8: // Cosine
                printf("Enter angle in radians: ");
                scanf("%lf", &angle);
                result = cosine(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 9: // Tangent
                printf("Enter angle in radians: ");
                scanf("%lf", &angle);
                result = tangent(angle);
                printf("Result: %.2lf\n", result);
                break;
            case 10: // Logarithm
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (result != -1)
                    printf("Result: %.2lf\n", result);
                break;
            case 11: // Natural Logarithm
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = natural_logarithm(num1);
                if (result != -1)
                    printf("Result: %.2lf\n", result);
                break;
            case 12: // Exit
                printf("Exiting the calculator. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}