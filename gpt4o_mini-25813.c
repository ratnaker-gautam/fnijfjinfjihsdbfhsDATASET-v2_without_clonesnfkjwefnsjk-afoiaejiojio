//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function declarations
void add();
void subtract();
void multiply();
void divide();
void power();
void squareRoot();
void displayMenu();
void handleOperation(int choice);

int main() {
    int choice;
    
    printf("Welcome to the C Scientific Calculator!\n");
    
    do {
        displayMenu();
        printf("Please enter your choice (1-7) or 0 to exit: ");
        scanf("%d", &choice);
        handleOperation(choice);
    } while (choice != 0);
    
    printf("Thank you for using the C Scientific Calculator. Goodbye!\n");
    return 0;
}

// Display the menu of options
void displayMenu() {
    printf("\n--- Calculator Menu ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (a^b)\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
}

// Handle the chosen operation
void handleOperation(int choice) {
    switch (choice) {
        case 1: add(); break;
        case 2: subtract(); break;
        case 3: multiply(); break;
        case 4: divide(); break;
        case 5: power(); break;
        case 6: squareRoot(); break;
        case 0: break; // Exiting the loop
        default: printf("Invalid choice. Please select a valid option.\n");
    }
}

// Function for Addition
void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

// Function for Subtraction
void subtract() {
    double a, b;
    printf("Enter two numbers to subtract (first - second): ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

// Function for Multiplication
void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

// Function for Division
void divide() {
    double a, b;
    printf("Enter two numbers to divide (numerator / denominator): ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %.2lf\n", a / b);
    } else {
        printf("Error: Division by zero is not allowed.\n");
    }
}

// Function for Power
void power() {
    double base, exponent;
    printf("Enter base and exponent (base ^ exponent): ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

// Function for Square Root
void squareRoot() {
    double number;
    printf("Enter a number to find its square root: ");
    scanf("%lf", &number);
    if (number < 0) {
        printf("Error: Square root of a negative number is not defined.\n");
    } else {
        printf("Result: %.2lf\n", sqrt(number));
    }
}