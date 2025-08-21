//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define BUFFER_SIZE 100

// Function Prototypes
void welcomeMessage();
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double squareRoot(double a);
double power(double base, double exponent);
bool isContinue(char c);

int main() {
    welcomeMessage();
    
    while (true) {
        displayMenu();
        
        int choice;
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);
        
        if (choice < 1 || choice > 7) {
            printf("Invalid choice! Please choose a number between 1 and 7.\n");
            continue;
        }
        
        double num1, num2, result;
        
        if (choice != 5) { // For all except square root
            printf("Enter first number: ");
            scanf("%lf", &num1);
        }
        
        if (choice == 1) { // Addition
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = add(num1, num2);
            printf("Result: %.2lf + %.2lf = %.2lf\n", num1, num2, result);
        } else if (choice == 2) { // Subtraction
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = subtract(num1, num2);
            printf("Result: %.2lf - %.2lf = %.2lf\n", num1, num2, result);
        } else if (choice == 3) { // Multiplication
            printf("Enter second number: ");
            scanf("%lf", &num2);
            result = multiply(num1, num2);
            printf("Result: %.2lf * %.2lf = %.2lf\n", num1, num2, result);
        } else if (choice == 4) { // Division
            printf("Enter second number: ");
            scanf("%lf", &num2);
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                continue;
            }
            result = divide(num1, num2);
            printf("Result: %.2lf / %.2lf = %.2lf\n", num1, num2, result);
        } else if (choice == 5) { // Square Root
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 < 0) {
                printf("Error: Cannot take the square root of a negative number.\n");
                continue;
            }
            result = squareRoot(num1);
            printf("Result: √%.2lf = %.2lf\n", num1, result);
        } else if (choice == 6) { // Power
            printf("Enter exponent: ");
            scanf("%lf", &num2);
            result = power(num1, num2);
            printf("Result: %.2lf ^ %.2lf = %.2lf\n", num1, num2, result);
        } else if (choice == 7) { // Exit
            printf("Exiting the calculator. Goodbye!\n");
            return 0;
        }
        
        char cont;
        printf("Do you want to perform another calculation? (y/n): ");
        scanf(" %c", &cont);
        if (!isContinue(cont)) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
    }
    
    return 0;
}

// Function Definitions
void welcomeMessage() {
    printf("Welcome to the Puzzling Scientific Calculator!\n");
    printf("-----------------------------------------------\n");
}

void displayMenu() {
    printf("\nMenu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Exit\n");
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

double squareRoot(double a) {
    return sqrt(a);
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

bool isContinue(char c) {
    return (c == 'y' || c == 'Y');
}