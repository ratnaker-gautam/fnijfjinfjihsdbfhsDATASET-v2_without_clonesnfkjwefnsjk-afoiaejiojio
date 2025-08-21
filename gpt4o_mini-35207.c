//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void add(double a, double b) {
    printf("Result: %.2f\n", a + b);
}

void subtract(double a, double b) {
    printf("Result: %.2f\n", a - b);
}

void multiply(double a, double b) {
    printf("Result: %.2f\n", a * b);
}

void divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero!\n");
    } else {
        printf("Result: %.2f\n", a / b);
    }
}

void power(double base, double exponent) {
    printf("Result: %.2f\n", pow(base, exponent));
}

void squareRoot(double number) {
    if (number < 0) {
        printf("Error: Cannot take square root of a negative number!\n");
    } else {
        printf("Result: %.2f\n", sqrt(number));
    }
}

void sine(double angle) {
    printf("Result: %.2f\n", sin(angle * M_PI / 180));
}

void cosine(double angle) {
    printf("Result: %.2f\n", cos(angle * M_PI / 180));
}

void tangent(double angle) {
    printf("Result: %.2f\n", tan(angle * M_PI / 180));
}

double logBase10(double number) {
    if (number <= 0) {
        printf("Error: Logarithm of non-positive number!\n");
        return -1;
    }
    return log10(number);
}

void displayMenu() {
    printf("\n*** Welcome to the Exciting Scientific Calculator! ***\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Logarithm (Base 10)\n");
    printf("11. Exit\n");
    printf("Choose an operation (1-11): ");
}

int main() {
    int choice;
    double num1, num2;

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 1 and 11.\n");
            // Clear input buffer
            while (getchar() != '\n');
            continue; // Go back to the menu
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                add(num1, num2);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                subtract(num1, num2);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                multiply(num1, num2);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                divide(num1, num2);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                power(num1, num2);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                squareRoot(num1);
                break;

            case 7:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                sine(num1);
                break;

            case 8:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                cosine(num1);
                break;

            case 9:
                printf("Enter angle in degrees: ");
                scanf("%lf", &num1);
                tangent(num1);
                break;

            case 10:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                double result = logBase10(num1);
                if (result != -1) {
                    printf("Result: %.2f\n", result);
                }
                break;

            case 11:
                printf("Thank you for using the Exciting Scientific Calculator! Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please select a number between 1 and 11.\n");
        }
    }

    return 0;
}