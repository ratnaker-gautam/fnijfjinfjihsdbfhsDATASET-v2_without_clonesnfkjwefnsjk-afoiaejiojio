//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display_menu() {
    printf("--------------------------------------------------------\n");
    printf(" Welcome to the Curious Math Exercise Program! 🎉\n");
    printf("--------------------------------------------------------\n");
    printf(" Choose your mathematical adventure:\n");
    printf(" 1. Calculate Square\n");
    printf(" 2. Calculate Cube\n");
    printf(" 3. Find Square Root\n");
    printf(" 4. Calculate Power\n");
    printf(" 5. Calculate Factorial\n");
    printf(" 6. Exit Program\n");
    printf("--------------------------------------------------------\n");
    printf(" Enter your choice (1-6): ");
}

double square(int number) {
    return number * number;
}

double cube(int number) {
    return number * number * number;
}

double square_root(double number) {
    if (number < 0) {
        printf(" 🔍 Oops! The square root of a negative number is not a real number! 🌌\n");
        return -1;
    }
    return sqrt(number);
}

double power(int base, int exponent) {
    return pow(base, exponent);
}

unsigned long long factorial(int number) {
    if (number < 0) {
        printf(" 🔍 Oops! Factorial of a negative number is not defined! 🌌\n");
        return 0;
    }
    unsigned long long result = 1;
    for (int i = 1; i <= number; ++i) {
        result *= i;
    }
    return result;
}

int main() {
    int choice, number, exponent;
    double result;

    while (1) {
        display_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("🔍 Oops! Please enter a valid number! 🌌\n");
            while(getchar() != '\n'); // clear buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf(" Enter a number to find its square: ");
                scanf("%d", &number);
                result = square(number);
                printf(" 🎈 The square of %d is %.2f.\n", number, result);
                break;
                
            case 2:
                printf(" Enter a number to find its cube: ");
                scanf("%d", &number);
                result = cube(number);
                printf(" 🎈 The cube of %d is %.2f.\n", number, result);
                break;

            case 3:
                printf(" Enter a number to find its square root: ");
                scanf("%d", &number);
                result = square_root(number);
                if (result >= 0) {
                    printf(" 🎈 The square root of %d is %.2f.\n", number, result);
                }
                break;

            case 4:
                printf(" Enter the base: ");
                scanf("%d", &number);
                printf(" Enter the exponent: ");
                scanf("%d", &exponent);
                result = power(number, exponent);
                printf(" 🎈 %d raised to the power of %d is %.2f.\n", number, exponent, result);
                break;

            case 5:
                printf(" Enter a number to calculate its factorial: ");
                scanf("%d", &number);
                result = factorial(number);
                if (result > 0) {
                    printf(" 🎈 The factorial of %d is %llu.\n", number, (unsigned long long)result);
                }
                break;

            case 6:
                printf(" 🚀 Thank you for exploring math with us! Goodbye! 👋\n");
                return 0;

            default:
                printf(" 🔍 Oops! Please choose a valid operation (1-6)!\n");
                break;
        }
        printf("\n");
    }

    return 0;
}