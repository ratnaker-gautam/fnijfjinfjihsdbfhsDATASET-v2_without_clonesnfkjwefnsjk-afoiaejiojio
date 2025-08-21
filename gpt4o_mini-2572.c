//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function declarations
void print_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double a);
void handle_error(int choice);

int main() {
    int choice;
    double num1, num2, result;

    do {
        print_menu();
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);

        if (choice < 1 || choice > 7) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        if (choice == 7) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);

        if (choice == 6) {
            result = square_root(num1);
            printf("The square root of %.2f is %.2f\n", num1, result);
        } else {
            printf("Enter second number: ");
            scanf("%lf", &num2);
            switch (choice) {
                case 1:
                    result = add(num1, num2);
                    printf("%.2f + %.2f = %.2f\n", num1, num2, result);
                    break;
                case 2:
                    result = subtract(num1, num2);
                    printf("%.2f - %.2f = %.2f\n", num1, num2, result);
                    break;
                case 3:
                    result = multiply(num1, num2);
                    printf("%.2f * %.2f = %.2f\n", num1, num2, result);
                    break;
                case 4:
                    if (num2 == 0) {
                        handle_error(choice);
                    } else {
                        result = divide(num1, num2);
                        printf("%.2f / %.2f = %.2f\n", num1, num2, result);
                    }
                    break;
                case 5:
                    result = power(num1, num2);
                    printf("%.2f ^ %.2f = %.2f\n", num1, num2, result);
                    break;
                default:
                    printf("Unexpected error occurred.\n");
                    break;
            }
        }

    } while (1);

    return 0;
}

// Function to print the menu options
void print_menu() {
    printf("\n++++++ Math Operations Menu ++++++\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
}

// Function for addition
double add(double a, double b) {
    return a + b;
}

// Function for subtraction
double subtract(double a, double b) {
    return a - b;
}

// Function for multiplication
double multiply(double a, double b) {
    return a * b;
}

// Function for division
double divide(double a, double b) {
    return a / b;
}

// Function for power
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function for square root
double square_root(double a) {
    return sqrt(a);
}

// Error handling for division by zero
void handle_error(int choice) {
    printf("Error: Division by zero is not allowed.\n");
    printf("Please select another operation or re-enter numbers.\n");
}