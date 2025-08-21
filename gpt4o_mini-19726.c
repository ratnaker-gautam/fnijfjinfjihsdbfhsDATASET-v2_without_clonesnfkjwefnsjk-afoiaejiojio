//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void calculateSquareRoot();
void calculatePower();
void calculateFactorial();
void calculateGCD();
void calculateLCM();
int factorial(int n);
int gcd(int a, int b);
int lcm(int a, int b);

int main() {
    int choice;

    while (1) {
        displayMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            // Clear the input buffer
            while(getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                calculateSquareRoot();
                break;
            case 2:
                calculatePower();
                break;
            case 3:
                calculateFactorial();
                break;
            case 4:
                calculateGCD();
                break;
            case 5:
                calculateLCM();
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please choose a number from 1 to 6.\n");
                break;
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n*** Math Operations Menu ***\n");
    printf("1. Calculate Square Root\n");
    printf("2. Calculate Power\n");
    printf("3. Calculate Factorial\n");
    printf("4. Calculate GCD\n");
    printf("5. Calculate LCM\n");
    printf("6. Exit\n");
    printf("Please enter your choice: ");
}

void calculateSquareRoot() {
    double number;
    printf("Enter a positive number: ");
    if (scanf("%lf", &number) != 1 || number < 0) {
        printf("Invalid input. Please enter a positive number.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    double result = sqrt(number);
    printf("The square root of %.2f is %.2f\n", number, result);
}

void calculatePower() {
    double base;
    int exponent;
    printf("Enter the base: ");
    if (scanf("%lf", &base) != 1) {
        printf("Invalid input. Please enter a number.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    printf("Enter the exponent: ");
    if (scanf("%d", &exponent) != 1) {
        printf("Invalid input. Please enter an integer.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    double result = pow(base, exponent);
    printf("%.2f raised to the power of %d is %.2f\n", base, exponent, result);
}

void calculateFactorial() {
    int number;
    printf("Enter a non-negative integer: ");
    if (scanf("%d", &number) != 1 || number < 0) {
        printf("Invalid input. Please enter a non-negative integer.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    int result = factorial(number);
    printf("The factorial of %d is %d\n", number, result);
}

void calculateGCD() {
    int num1, num2;
    printf("Enter two non-negative integers: ");
    if (scanf("%d %d", &num1, &num2) != 2 || num1 < 0 || num2 < 0) {
        printf("Invalid input. Please enter two non-negative integers.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    int result = gcd(num1, num2);
    printf("The GCD of %d and %d is %d\n", num1, num2, result);
}

void calculateLCM() {
    int num1, num2;
    printf("Enter two non-negative integers: ");
    if (scanf("%d %d", &num1, &num2) != 2 || num1 < 0 || num2 < 0) {
        printf("Invalid input. Please enter two non-negative integers.\n");
        // Clear the input buffer
        while(getchar() != '\n');
        return;
    }
    int result = lcm(num1, num2);
    printf("The LCM of %d and %d is %d\n", num1, num2, result);
}

int factorial(int n) {
    if (n == 0 || n == 1) return 1;
    else return n * factorial(n - 1);
}

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}