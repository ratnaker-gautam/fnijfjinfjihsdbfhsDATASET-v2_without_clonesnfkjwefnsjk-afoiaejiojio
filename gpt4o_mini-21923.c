//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genius
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("Welcome to the Scientific Calculator!\n");
    printf("Select an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Sine\n");
    printf("6. Cosine\n");
    printf("7. Tangent\n");
    printf("8. Square Root\n");
    printf("9. Power\n");
    printf("10. Logarithm\n");
    printf("11. Exit\n");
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
        printf("Error! Division by zero.\n");
        return NAN;
    }
}

double sine(double angle) {
    return sin(angle * (M_PI / 180.0)); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180.0)); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180.0)); // Convert to radians
}

double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error! Square root of negative number.\n");
        return NAN;
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double logarithm(double a) {
    if (a > 0) {
        return log(a);
    } else {
        printf("Error! Logarithm of non-positive number.\n");
        return NAN;
    }
}

int main() {
    int choice;
    double num1, num2, result;

    do {
        displayMenu();
        printf("Enter your choice (1-11): ");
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
                if (result == NAN) break;
                printf("Result: %.2lf\n", result);
                break;
            case 5:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                printf("Enter number: ");
                scanf("%lf", &num1);
                result = squareRoot(num1);
                if (result == NAN) break;
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                printf("Enter number: ");
                scanf("%lf", &num1);
                result = logarithm(num1);
                if (result == NAN) break;
                printf("Result: %.2lf\n", result);
                break;
            case 11:
                printf("Exiting the Calculator. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
        printf("\n");
    } while (choice != 11);

    return 0;
}