//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function declarations
void add();
void subtract();
void multiply();
void divide();
void exponentiate();
void displayMenu();
int getChoice();

int main() {
    int choice;
    
    do {
        displayMenu();
        choice = getChoice();
        
        switch (choice) {
            case 1:
                add();
                break;
            case 2:
                subtract();
                break;
            case 3:
                multiply();
                break;
            case 4:
                divide();
                break;
            case 5:
                exponentiate();
                break;
            case 6:
                printf("Exiting the calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

// Function to perform addition
void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a + b);
}

// Function to perform subtraction
void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a - b);
}

// Function to perform multiplication
void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf\n", a * b);
}

// Function to perform division
void divide() {
    double a, b;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &a, &b);
    
    if(b == 0) {
        printf("Error: Division by zero is not allowed.\n");
    } else {
        printf("Result: %.2lf\n", a / b);
    }
}

// Function to perform exponentiation
void exponentiate() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

// Function to display the menu
void displayMenu() {
    printf("\nSimple Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Exit\n");
    printf("Choose an operation: ");
}

// Function to get the user's choice
int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}