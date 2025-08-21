//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 100

void clearInputBuffer() {
    while (getchar() != '\n');
}

void displayMenu() {
    printf("===================================\n");
    printf("         C Scientific Calculator   \n");
    printf("===================================\n");
    printf("Select an operation:\n");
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
    printf("===================================\n");
    printf("Enter your choice (1-10): ");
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
        printf("Error: Division by zero!\n");
        return NAN;
    }
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Square root of negative number!\n");
        return NAN;
    }
}

double sine(double angle) {
    return sin(angle * (M_PI / 180));
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180));
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180));
}

int main() {
    int choice;
    double num1, num2;
    bool running = true;

    while (running) {
        displayMenu();
        while (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 1 and 10.\n");
            clearInputBuffer();
            displayMenu();
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                double divResult = divide(num1, num2);
                if (!isnan(divResult)) {
                    printf("Result: %.2lf\n", divResult);
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                double sqrtResult = squareRoot(num1);
                if (!isnan(sqrtResult)) {
                    printf("Result: %.2lf\n", sqrtResult);
                }
                break;
            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", sine(num1));
                break;
            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", cosine(num1));
                break;
            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                printf("Result: %.2lf\n", tangent(num1));
                break;
            case 10:
                running = false;
                printf("Exiting calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select a valid operation (1-10).\n");
                break;
        }
        printf("\n");
    }

    return 0;
}