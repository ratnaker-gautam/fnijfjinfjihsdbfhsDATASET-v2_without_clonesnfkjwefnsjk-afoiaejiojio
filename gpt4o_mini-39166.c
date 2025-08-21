//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Function declarations */
void showMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
void clearBuffer();

int main() {
    int choice;
    double num1, num2, result;

    do {
        showMenu();
        printf("Enter your choice (1-6 or 0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("Invalid input. Please enter a number between 0 - 6.\n");
            continue;
        }

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    clearBuffer();
                    printf("Invalid input. Please enter two numbers.\n");
                    continue;
                }
                result = add(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 2:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    clearBuffer();
                    printf("Invalid input. Please enter two numbers.\n");
                    continue;
                }
                result = subtract(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 3:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    clearBuffer();
                    printf("Invalid input. Please enter two numbers.\n");
                    continue;
                }
                result = multiply(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 4:
                printf("Enter two numbers: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    clearBuffer();
                    printf("Invalid input. Please enter two numbers.\n");
                    continue;
                }
                if (num2 == 0) {
                    printf("Error: Division by zero.\n");
                    break;
                }
                result = divide(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 5:
                printf("Enter the base and exponent: ");
                if (scanf("%lf %lf", &num1, &num2) != 2) {
                    clearBuffer();
                    printf("Invalid input. Please enter base and exponent.\n");
                    continue;
                }
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                if (scanf("%lf", &num1) != 1) {
                    clearBuffer();
                    printf("Invalid input. Please enter a number.\n");
                    continue;
                }
                if (num1 < 0) {
                    printf("Error: Cannot take square root of negative number.\n");
                    break;
                }
                result = squareRoot(num1);
                printf("Result: %.2lf\n", result);
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (1);

    return 0;
}

void showMenu() {
    printf("\nScientific Calculator\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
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

double squareRoot(double a) {
    return sqrt(a);
}

void clearBuffer() {
    while (getchar() != '\n'); // clear the input buffer
}