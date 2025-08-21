//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void display_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double square_root(double x);

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        display_menu();
        printf("Enter your choice (1-6, 0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (choice < 1 || choice > 6) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);

        if (choice == 6) {  // Square root function only requires one input
            result = square_root(num1);
            printf("Result: √%.2lf = %.2lf\n", num1, result);
        } else {
            printf("Enter second number: ");
            scanf("%lf", &num2);
            switch (choice) {
                case 1:
                    result = add(num1, num2);
                    printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
                    break;
                case 2:
                    result = subtract(num1, num2);
                    printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
                    break;
                case 3:
                    result = multiply(num1, num2);
                    printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
                    break;
                case 4:
                    if (num2 != 0) {
                        result = divide(num1, num2);
                        printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
                    } else {
                        printf("Error: Division by zero.\n");
                    }
                    break;
                case 5:
                    result = power(num1, num2);
                    printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                    break;
                default:
                    printf("Unexpected error occurred.\n");
            }
        }
    }
    return 0;
}

void display_menu() {
    printf("\n=== C Scientific Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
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

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double x) {
    return sqrt(x);
}