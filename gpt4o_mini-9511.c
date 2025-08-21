//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void addNumbers();
void subtractNumbers();
void multiplyNumbers();
void divideNumbers();
void calculateSquareRoot();
void calculatePower();
void calculateFactorial();

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter your choice (1-7, or 0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // clear invalid input
            continue;
        }

        switch (choice) {
            case 1:
                addNumbers();
                break;
            case 2:
                subtractNumbers();
                break;
            case 3:
                multiplyNumbers();
                break;
            case 4:
                divideNumbers();
                break;
            case 5:
                calculateSquareRoot();
                break;
            case 6:
                calculatePower();
                break;
            case 7:
                calculateFactorial();
                break;
            case 0:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n-------------------\n");
    printf("Math Operations Menu\n");
    printf("-------------------\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Factorial\n");
    printf("0. Exit\n");
}

void addNumbers() {
    double num1, num2;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 + num2);
}

void subtractNumbers() {
    double num1, num2;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 - num2);
}

void multiplyNumbers() {
    double num1, num2;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 * num2);
}

void divideNumbers() {
    double num1, num2;
    printf("Enter two numbers to divide: ");
    scanf("%lf %lf", &num1, &num2);
    if (num2 != 0) {
        printf("Result: %.2lf\n", num1 / num2);
    } else {
        printf("Error: Division by zero is undefined.\n");
    }
}

void calculateSquareRoot() {
    double num;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &num);
    if (num < 0) {
        printf("Error: Cannot take the square root of a negative number.\n");
    } else {
        printf("Square Root: %.2lf\n", sqrt(num));
    }
}

void calculatePower() {
    double base, exponent;
    printf("Enter the base and the exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void calculateFactorial() {
    int num;
    long long factorial = 1;
    printf("Enter a non-negative integer to find its factorial: ");
    scanf("%d", &num);
    if (num < 0) {
        printf("Error: Factorial is not defined for negative numbers.\n");
    } else {
        for (int i = 1; i <= num; i++) {
            factorial *= i;
        }
        printf("Factorial of %d: %lld\n", num, factorial);
    }
}