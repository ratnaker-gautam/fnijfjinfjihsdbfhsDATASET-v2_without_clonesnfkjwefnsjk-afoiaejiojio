//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to display the menu
void displayMenu() {
    printf("****************************\n");
    printf("*      Arithmetic Artist    *\n");
    printf("****************************\n");
    printf("Choose an operation:\n");
    printf("1 - Addition\n");
    printf("2 - Subtraction\n");
    printf("3 - Multiplication\n");
    printf("4 - Division\n");
    printf("5 - Square Root\n");
    printf("6 - Exponential\n");
    printf("7 - Random Number Generation\n");
    printf("0 - Exit\n");
    printf("****************************\n");
    printf("Your choice: ");
}

// Function to perform addition
void addition() {
    double a, b, result;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    result = a + b;
    printf("The result of %.2lf + %.2lf = %.2lf\n", a, b, result);
}

// Function to perform subtraction
void subtraction() {
    double a, b, result;
    printf("Enter two numbers to subtract (a - b): ");
    scanf("%lf %lf", &a, &b);
    result = a - b;
    printf("The result of %.2lf - %.2lf = %.2lf\n", a, b, result);
}

// Function to perform multiplication
void multiplication() {
    double a, b, result;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    result = a * b;
    printf("The result of %.2lf * %.2lf = %.2lf\n", a, b, result);
}

// Function to perform division
void division() {
    double a, b, result;
    printf("Enter two numbers to divide (a / b): ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        result = a / b;
        printf("The result of %.2lf / %.2lf = %.2lf\n", a, b, result);
    } else {
        printf("Error: Division by zero!\n");
    }
}

// Function to calculate square root
void squareRoot() {
    double a, result;
    printf("Enter a number to find the square root: ");
    scanf("%lf", &a);
    if (a < 0) {
        printf("Error: Cannot compute square root of a negative number!\n");
    } else {
        result = sqrt(a);
        printf("The square root of %.2lf = %.2lf\n", a, result);
    }
}

// Function to calculate exponential
void exponential() {
    double base, exponent, result;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    result = pow(base, exponent);
    printf("%.2lf raised to the power of %.2lf = %.2lf\n", base, exponent, result);
}

// Function to generate a random number
void randomNumberGeneration() {
    int lower, upper;
    printf("Enter lower limit and upper limit for random number generation: ");
    scanf("%d %d", &lower, &upper);
    
    if (lower > upper) {
        printf("Error: Lower limit should be less than upper limit!\n");
    } else {
        srand(time(0)); // Seed for random number generation
        int randomNum = (rand() % (upper - lower + 1)) + lower;
        printf("Your random number between %d and %d is: %d\n", lower, upper, randomNum);
    }
}

// Main function
int main() {
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addition();
                break;
            case 2:
                subtraction();
                break;
            case 3:
                multiplication();
                break;
            case 4:
                division();
                break;
            case 5:
                squareRoot();
                break;
            case 6:
                exponential();
                break;
            case 7:
                randomNumberGeneration();
                break;
            case 0:
                printf("Exiting the program. Thank you for using Arithmetic Artist!\n");
                exit(0);
            default:
                printf("Error: Invalid choice! Please select again.\n");
                break;
        }
    }
    
    return 0;
}