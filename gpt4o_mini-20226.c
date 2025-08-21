//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100

void clearBuffer() {
    while (getchar() != '\n');
}

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double squareRoot(double num);
void displayMenu();
double getNumber();

int main() {
    int choice;
    
    printf("Welcome to the Brave Scientific Calculator!\n");
    
    do {
        displayMenu();
        printf("Enter your choice (1-6) or 0 to exit: ");
        scanf("%d", &choice);
        clearBuffer();

        if (choice == 0) {
            printf("Thank you for using the Brave Scientific Calculator! Goodbye!\n");
            break;
        }

        // Ensure the choice is valid
        if (choice < 1 || choice > 6) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        double num1, num2, result;
        switch (choice) {
            case 1:
                num1 = getNumber();
                num2 = getNumber();
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 2:
                num1 = getNumber();
                num2 = getNumber();
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 3:
                num1 = getNumber();
                num2 = getNumber();
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 4:
                num1 = getNumber();
                num2 = getNumber();
                if (num2 == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                } else {
                    result = divide(num1, num2);
                    printf("Result: %.2f\n", result);
                }
                break;

            case 5:
                num1 = getNumber();
                num2 = getNumber();
                result = power(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case 6:
                num1 = getNumber();
                if (num1 < 0) {
                    printf("Error: Cannot compute square root of a negative number.\n");
                } else {
                    result = squareRoot(num1);
                    printf("Result: %.2f\n", result);
                }
                break;
        }

    } while (1);
    
    return 0;
}

void displayMenu() {
    printf("\n--- Calculator Menu ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
}

double getNumber() {
    double num;
    printf("Enter a number: ");
    while (scanf("%lf", &num) != 1) {
        printf("Invalid input. Please enter a valid number: ");
        clearBuffer();
    }
    clearBuffer(); // Clear the buffer after valid input
    return num;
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

double squareRoot(double num) {
    return sqrt(num);
}