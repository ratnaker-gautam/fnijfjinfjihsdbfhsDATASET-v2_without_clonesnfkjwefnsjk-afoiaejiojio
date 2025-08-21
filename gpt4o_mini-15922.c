//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

void display_menu() {
    printf("\n--- Math Operations Menu ---\n");
    printf("1. Calculate Factorial\n");
    printf("2. Calculate Power\n");
    printf("3. Calculate Square Root\n");
    printf("4. Calculate GCD\n");
    printf("5. Exit\n");
    printf("----------------------------\n");
}

long long factorial(int n) {
    if (n < 0) {
        printf("Factorial is not defined for negative numbers.\n");
        return -1;
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

double power(double base, int exponent) {
    return pow(base, exponent);
}

double square_root(double value) {
    if (value < 0) {
        printf("Square root is not defined for negative numbers.\n");
        return -1;
    }
    return sqrt(value);
}

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

void calculate_factorial() {
    int num;
    printf("Enter a number to calculate its factorial: ");
    scanf("%d", &num);
    long long result = factorial(num);
    if (result != -1) {
        printf("Factorial of %d is %lld.\n", num, result);
    }
}

void calculate_power() {
    double base;
    int exponent;
    printf("Enter base: ");
    scanf("%lf", &base);
    printf("Enter exponent: ");
    scanf("%d", &exponent);
    double result = power(base, exponent);
    printf("%.2lf raised to the power of %d is %.2lf.\n", base, exponent, result);
}

void calculate_square_root() {
    double value;
    printf("Enter a number to calculate its square root: ");
    scanf("%lf", &value);
    double result = square_root(value);
    if (result != -1) {
        printf("Square root of %.2lf is %.2lf.\n", value, result);
    }
}

void calculate_gcd() {
    int a, b;
    printf("Enter two numbers to calculate their GCD: ");
    scanf("%d %d", &a, &b);
    int result = gcd(a, b);
    printf("GCD of %d and %d is %d.\n", a, b, result);
}

int main() {
    int choice;
    do {
        display_menu();
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                calculate_factorial();
                break;
            case 2:
                calculate_power();
                break;
            case 3:
                calculate_square_root();
                break;
            case 4:
                calculate_gcd();
                break;
            case 5:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);
    
    return 0;
}