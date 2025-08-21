//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (base e)\n");
    printf("0. Exit\n");
    printf("=============================\n");
    printf("Choose an operation: ");
}

double getInput() {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    return num;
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
        printf("Error: Division by zero is not allowed.\n");
        return NAN;
    }
    return a / b;
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Cannot take square root of a negative number.\n");
        return NAN;
    }
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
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

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number is undefined.\n");
        return NAN;
    }
    return log(a);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                num1 = getInput();
                num2 = getInput();
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                num1 = getInput();
                num2 = getInput();
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                num1 = getInput();
                num2 = getInput();
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                num1 = getInput();
                num2 = getInput();
                result = divide(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 5:
                num1 = getInput();
                result = squareRoot(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                num1 = getInput();
                num2 = getInput();
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 7:
                num1 = getInput();
                result = sine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 8:
                num1 = getInput();
                result = cosine(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 9:
                num1 = getInput();
                result = tangent(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 10:
                num1 = getInput();
                result = logarithm(num1);
                printf("Result: %.2lf\n", result);
                break;
            case 0:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}