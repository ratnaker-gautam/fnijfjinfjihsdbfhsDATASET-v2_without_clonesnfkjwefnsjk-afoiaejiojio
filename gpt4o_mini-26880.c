//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void displayMenu() {
    printf("Math Operations Menu:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Exponentiation (^)\n");
    printf("6. Exit\n");
    printf("Select an operation (1-6): ");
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
        printf("Error: Division by zero is not allowed!\n");
        return NAN; // Not a Number for error case
    }
    return a / b;
}

double exponentiate(double base, double exp) {
    return pow(base, exp);
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        if (choice == 6) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 6) {
            printf("Invalid choice! Please select a valid option.\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);

        if (choice == 5) {
            printf("Enter exponent: ");
            scanf("%lf", &num2);
            result = exponentiate(num1, num2);
        } else {
            printf("Enter second number: ");
            scanf("%lf", &num2);

            switch (choice) {
                case 1:
                    result = add(num1, num2);
                    break;
                case 2:
                    result = subtract(num1, num2);
                    break;
                case 3:
                    result = multiply(num1, num2);
                    break;
                case 4:
                    result = divide(num1, num2);
                    if (isnan(result)) {
                        // Skip printing result on division by zero
                        continue;
                    }
                    break;
                default:
                    printf("Invalid operation in switch-case.\n");
                    continue;
            }
        }

        printf("The result is: %.2lf\n", result);
    }

    return 0;
}