//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the power of a number
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function to calculate the factorial of a number
double factorial(int n) {
    double result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the nth root of a number
double nth_root(double number, int n) {
    return pow(number, 1.0/n);
}

int main() {
    int choice;
    double num1, num2, result;

    // Menu options
    printf("1. Calculate power\n");
    printf("2. Calculate factorial\n");
    printf("3. Calculate nth root\n");
    printf("4. Exit\n");

    // Get user choice
    scanf("%d", &choice);

    // Perform calculation based on user choice
    switch (choice) {
        case 1:
            printf("Enter base and exponent: ");
            scanf("%lf %lf", &num1, &num2);
            result = power(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 2:
            printf("Enter number: ");
            scanf("%lf", &num1);
            result = factorial(num1);
            printf("Result: %lf\n", result);
            break;
        case 3:
            printf("Enter number and n: ");
            scanf("%lf %d", &num1, &num2);
            result = nth_root(num1, num2);
            printf("Result: %lf\n", result);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
            break;
    }

    return 0;
}