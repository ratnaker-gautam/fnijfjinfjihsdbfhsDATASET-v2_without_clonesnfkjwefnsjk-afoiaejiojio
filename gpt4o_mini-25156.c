//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void show_welcome_message();
void show_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double number);
void clear_input_buffer();

int main() {
    show_welcome_message();

    int choice;
    double num1, num2, result;

    while (1) {
        show_menu();

        printf("Please select an operation (0 to exit): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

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
                printf("Enter two numbers (denominator cannot be zero): ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Cannot divide by zero!\n");
                }
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2lf\n", result);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                if (num1 >= 0) {
                    result = square_root(num1);
                    printf("Result: %.2lf\n", result);
                } else {
                    printf("Error: Cannot compute square root of a negative number!\n");
                }
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        clear_input_buffer();
    }

    return 0;
}

void show_welcome_message() {
    printf("***********************************\n");
    printf("**                               **\n");
    printf("**     Welcome to C Calculator   **\n");
    printf("**                               **\n");
    printf("***********************************\n");
}

void show_menu() {
    printf("\nSelect operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");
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

double square_root(double number) {
    return sqrt(number);
}

void clear_input_buffer() {
    while (getchar() != '\n'); // clear the buffer until newline
}