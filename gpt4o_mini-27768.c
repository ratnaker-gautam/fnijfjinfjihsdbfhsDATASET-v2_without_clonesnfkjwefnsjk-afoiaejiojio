//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

// Function prototypes
int get_integer_input(const char *prompt);
void display_menu();
int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
double divide(int a, int b);
bool is_valid_integer(const char *str);

// Main function
int main() {
    int choice;
    int num1, num2;
    double result;
    bool running = true;

    while (running) {
        display_menu();
        choice = get_integer_input("Select an operation (1-5, 0 to exit): ");

        if (choice == 0) {
            printf("Exiting the calculator. Goodbye!\n");
            running = false;
            continue;
        }

        if (choice < 1 || choice > 5) {
            printf("Invalid choice! Please select a valid operation.\n");
            continue;
        }

        num1 = get_integer_input("Enter the first integer: ");
        num2 = get_integer_input("Enter the second integer: ");

        switch (choice) {
            case 1:
                result = add(num1, num2);
                printf("Result of addition: %d + %d = %.0f\n", num1, num2, result);
                break;
            case 2:
                result = subtract(num1, num2);
                printf("Result of subtraction: %d - %d = %.0f\n", num1, num2, result);
                break;
            case 3:
                result = multiply(num1, num2);
                printf("Result of multiplication: %d * %d = %.0f\n", num1, num2, result);
                break;
            case 4:
                if (num2 == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                } else {
                    result = divide(num1, num2);
                    printf("Result of division: %d / %d = %.2f\n", num1, num2, result);
                }
                break;
            case 5:
                printf("Exiting the calculator. Goodbye!\n");
                running = false;
                break;
        }
    }

    return 0;
}

// Function to display the menu
void display_menu() {
    printf("\n-- Simple Calculator --\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exit\n");
}

// Function to add two integers
int add(int a, int b) {
    return a + b;
}

// Function to subtract two integers
int subtract(int a, int b) {
    return a - b;
}

// Function to multiply two integers
int multiply(int a, int b) {
    return a * b;
}

// Function to divide two integers
double divide(int a, int b) {
    return (double)a / b;
}

// Function to get valid integer input from the user
int get_integer_input(const char *prompt) {
    char input[20];
    int num;

    while (true) {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);

        if (is_valid_integer(input)) {
            num = atoi(input);
            return num;
        } else {
            printf("Invalid input! Please enter a valid integer.\n");
        }
    }
}

// Function to check if string is a valid integer
bool is_valid_integer(const char *str) {
    char *endptr;
    
    // Check if the string can be converted to a long
    long value = strtol(str, &endptr, 10);
    
    // Check if the entire string is a valid integer
    if (*endptr != '\n' && *endptr != '\0') {
        return false; // Not a valid integer
    }

    // Check for overflow and underflow
    if (value < INT_MIN || value > INT_MAX) {
        return false; // Out of range
    }

    return true;
}