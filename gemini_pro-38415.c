//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to perform addition
double add(double num1, double num2) {
    return num1 + num2;
}

// Function to perform subtraction
double subtract(double num1, double num2) {
    return num1 - num2;
}

// Function to perform multiplication
double multiply(double num1, double num2) {
    return num1 * num2;
}

// Function to perform division
double divide(double num1, double num2) {
    if (num2 == 0) {
        printf("Error: Division by zero is not allowed.\n");
        return NAN;
    } else {
        return num1 / num2;
    }
}

// Function to perform exponentiation
double power(double num1, double num2) {
    return pow(num1, num2);
}

// Function to perform square root
double sqrt(double num) {
    if (num < 0) {
        printf("Error: Square root of negative numbers is not allowed.\n");
        return NAN;
    } else {
        return sqrt(num);
    }
}

// Function to perform trigonometric functions
double trig(int choice, double num) {
    switch (choice) {
        case 1:
            return sin(num);
        case 2:
            return cos(num);
        case 3:
            return tan(num);
        default:
            printf("Error: Invalid choice.\n");
            return NAN;
    }
}

// Function to print the menu
void printMenu() {
    printf("********************************************************\n");
    printf("* Scientific Calculator Implementation in C *\n");
    printf("********************************************************\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Exit\n");
    printf("********************************************************\n");
}

// Main function
int main() {
    int choice;
    double num1, num2;

    // Print the menu
    printMenu();

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the selected operation
    switch (choice) {
        case 1:
            // Addition
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", add(num1, num2));
            break;
        case 2:
            // Subtraction
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", subtract(num1, num2));
            break;
        case 3:
            // Multiplication
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", multiply(num1, num2));
            break;
        case 4:
            // Division
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", divide(num1, num2));
            break;
        case 5:
            // Exponentiation
            printf("Enter a number and its exponent: ");
            scanf("%lf %lf", &num1, &num2);
            printf("Result: %.2lf\n", power(num1, num2));
            break;
        case 6:
            // Square root
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Result: %.2lf\n", sqrt(num1));
            break;
        case 7:
            // Trigonometric functions
            int trigChoice;
            printf("Enter a number: ");
            scanf("%lf", &num1);
            printf("Choose a function:\n1. Sine\n2. Cosine\n3. Tangent\n");
            scanf("%d", &trigChoice);
            printf("Result: %.2lf\n", trig(trigChoice, num1));
            break;
        case 8:
            // Exit
            printf("Exiting the calculator.\n");
            exit(0);
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}