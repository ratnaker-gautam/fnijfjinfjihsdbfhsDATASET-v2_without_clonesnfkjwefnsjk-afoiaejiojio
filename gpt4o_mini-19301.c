//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 100

// Function prototypes
void show_menu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double x);
void clear_input_buffer();

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        show_menu();
        printf("Enter your choice (1-6, 0 to exit): ");
        scanf("%d", &choice);
        clear_input_buffer();

        // Exit condition
        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        // Prompt for first number
        printf("Enter first number: ");
        scanf("%lf", &num1);
        clear_input_buffer();

        // If choice is for binary operations, prompt for second number
        if (choice >= 1 && choice <= 5) {
            printf("Enter second number: ");
            scanf("%lf", &num2);
            clear_input_buffer();
        }

        // Perform calculations based on user choice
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
                    printf("Error: Division by zero is undefined.\n");
                }
                break;
            case 5:
                result = power(num1, num2);
                printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
                break;
            case 6:
                if (num1 >= 0) {
                    result = square_root(num1);
                    printf("Result: sqrt(%.2lf) = %.2lf\n", num1, result);
                } else {
                    printf("Error: Cannot compute square root of a negative number.\n");
                }
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}

// Function to show the calculator menu
void show_menu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");
}

// Function to add two numbers
double add(double a, double b) {
    return a + b;
}

// Function to subtract two numbers
double subtract(double a, double b) {
    return a - b;
}

// Function to multiply two numbers
double multiply(double a, double b) {
    return a * b;
}

// Function to divide two numbers
double divide(double a, double b) {
    return a / b;
}

// Function to calculate the power of a number
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function to calculate the square root of a number
double square_root(double x) {
    return sqrt(x);
}

// Utility function to clear the input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}