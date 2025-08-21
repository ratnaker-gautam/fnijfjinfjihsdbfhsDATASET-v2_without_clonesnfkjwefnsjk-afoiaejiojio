//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double, double);
double subtract(double, double);
double multiply(double, double);
double divide(double, double);
double power(double, double);
double squareRoot(double);
double factorial(double);

// Main function
int main() {
    // Declare variables
    double num1, num2;
    int choice;

    // Display the menu
    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Factorial\n");
    printf("8. Exit\n");

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the calculation based on the user's choice
    switch (choice) {
        case 1:
            // Get the two numbers from the user
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            printf("Enter the second number: ");
            scanf("%lf", &num2);

            // Add the two numbers and display the result
            printf("Result: %.2lf\n", add(num1, num2));
            break;
        case 2:
            // Get the two numbers from the user
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            printf("Enter the second number: ");
            scanf("%lf", &num2);

            // Subtract the second number from the first number and display the result
            printf("Result: %.2lf\n", subtract(num1, num2));
            break;
        case 3:
            // Get the two numbers from the user
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            printf("Enter the second number: ");
            scanf("%lf", &num2);

            // Multiply the two numbers and display the result
            printf("Result: %.2lf\n", multiply(num1, num2));
            break;
        case 4:
            // Get the two numbers from the user
            printf("Enter the first number: ");
            scanf("%lf", &num1);
            printf("Enter the second number: ");
            scanf("%lf", &num2);

            // Divide the first number by the second number and display the result
            printf("Result: %.2lf\n", divide(num1, num2));
            break;
        case 5:
            // Get the base and exponent from the user
            printf("Enter the base: ");
            scanf("%lf", &num1);
            printf("Enter the exponent: ");
            scanf("%lf", &num2);

            // Calculate the power and display the result
            printf("Result: %.2lf\n", power(num1, num2));
            break;
        case 6:
            // Get the number from the user
            printf("Enter the number: ");
            scanf("%lf", &num1);

            // Calculate the square root and display the result
            printf("Result: %.2lf\n", squareRoot(num1));
            break;
        case 7:
            // Get the number from the user
            printf("Enter the number: ");
            scanf("%lf", &num1);

            // Calculate the factorial and display the result
            printf("Result: %.2lf\n", factorial(num1));
            break;
        case 8:
            // Exit the program
            exit(0);
        default:
            // Invalid choice
            printf("Invalid choice. Please enter a number between 1 and 8.\n");
    }

    return 0;
}

// Function to add two numbers
double add(double num1, double num2) {
    return num1 + num2;
}

// Function to subtract two numbers
double subtract(double num1, double num2) {
    return num1 - num2;
}

// Function to multiply two numbers
double multiply(double num1, double num2) {
    return num1 * num2;
}

// Function to divide two numbers
double divide(double num1, double num2) {
    return num1 / num2;
}

// Function to calculate the power of a number
double power(double num1, double num2) {
    return pow(num1, num2);
}

// Function to calculate the square root of a number
double squareRoot(double num1) {
    return sqrt(num1);
}

// Function to calculate the factorial of a number
double factorial(double num1) {
    double result = 1;
    for (double i = 1; i <= num1; i++) {
        result *= i;
    }
    return result;
}