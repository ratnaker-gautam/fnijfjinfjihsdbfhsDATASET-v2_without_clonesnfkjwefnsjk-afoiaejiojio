//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("========================================\n");
    printf("        Welcome to SciCalc 3000       \n");
    printf("========================================\n");
}

void showMenu() {
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Exit\n");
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
        printf("Error: Division by zero.\n");
        return NAN;  // Not a Number
    }
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Cannot take square root of negative number.\n");
        return NAN;
    }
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

void performOperation(int choice) {
    double a, b, result;

    switch(choice) {
        case 1:
            printf("Enter first number: ");
            scanf("%lf", &a);
            printf("Enter second number: ");
            scanf("%lf", &b);
            result = add(a, b);
            printf("Result: %.2f\n", result);
            break;
        case 2:
            printf("Enter first number: ");
            scanf("%lf", &a);
            printf("Enter second number: ");
            scanf("%lf", &b);
            result = subtract(a, b);
            printf("Result: %.2f\n", result);
            break;
        case 3:
            printf("Enter first number: ");
            scanf("%lf", &a);
            printf("Enter second number: ");
            scanf("%lf", &b);
            result = multiply(a, b);
            printf("Result: %.2f\n", result);
            break;
        case 4:
            printf("Enter first number: ");
            scanf("%lf", &a);
            printf("Enter second number: ");
            scanf("%lf", &b);
            result = divide(a, b);
            if (!isnan(result)) {
                printf("Result: %.2f\n", result);
            }
            break;
        case 5:
            printf("Enter base: ");
            scanf("%lf", &a);
            printf("Enter exponent: ");
            scanf("%lf", &b);
            result = power(a, b);
            printf("Result: %.2f\n", result);
            break;
        case 6:
            printf("Enter number: ");
            scanf("%lf", &a);
            result = squareRoot(a);
            if (!isnan(result)) {
                printf("Result: %.2f\n", result);
            }
            break;
        case 7:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = sine(a);
            printf("Result: %.2f\n", result);
            break;
        case 8:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = cosine(a);
            printf("Result: %.2f\n", result);
            break;
        case 9:
            printf("Enter angle in degrees: ");
            scanf("%lf", &a);
            result = tangent(a);
            printf("Result: %.2f\n", result);
            break;
        case 10:
            printf("Exiting the calculator. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
    }
}

int main() {
    int choice;

    displayWelcomeMessage();

    while(1) {
        showMenu();
        printf("Enter your choice (1-10): ");
        scanf("%d", &choice);
        performOperation(choice);
    }

    return 0;
}