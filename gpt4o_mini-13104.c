//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 100
#define MIN_NUM 1
#define MAX_ATTEMPTS 5

// Function to generate a random number between MIN_NUM and MAX_NUM
int generate_random_number() {
    return (rand() % (MAX_NUM - MIN_NUM + 1)) + MIN_NUM;
}

// Function to calculate the square root of a number
double calculate_square_root(int number) {
    return sqrt(number);
}

// Function to calculate the factorial of a number
unsigned long long calculate_factorial(int number) {
    if (number < 0) return 0; // Factorial for negative numbers is undefined
    if (number == 0) return 1; // 0! is 1
    unsigned long long result = 1;
    for (int i = 1; i <= number; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the power of a number
double calculate_power(double base, int exponent) {
    return pow(base, exponent);
}

// Function to display the menu
void display_menu() {
    printf("Welcome to the Math Fun Program!\n");
    printf("Choose an option:\n");
    printf("1. Generate a random number\n");
    printf("2. Calculate the square root of a number\n");
    printf("3. Calculate the factorial of a number\n");
    printf("4. Calculate power of a number\n");
    printf("5. Exit\n");
}

int main() {
    int option, number, exponent;
    double base;

    // Seed the random number generator
    srand(time(NULL));

    do {
        display_menu();
        printf("Enter your choice (1-5): ");
        scanf("%d", &option);

        switch (option) {
            case 1: {
                printf("Generating a random number between %d and %d...\n", MIN_NUM, MAX_NUM);
                int random_number = generate_random_number();
                printf("Your random number is: %d\n", random_number);
                break;
            }
            case 2: {
                printf("Enter a number to calculate its square root: ");
                scanf("%d", &number);
                if (number < 0) {
                    printf("Oops! Cannot calculate the square root of a negative number.\n");
                } else {
                    double root = calculate_square_root(number);
                    printf("The square root of %d is: %.2f\n", number, root);
                }
                break;
            }
            case 3: {
                printf("Enter a non-negative integer to calculate its factorial: ");
                scanf("%d", &number);
                if (number < 0) {
                    printf("Oops! Factorial is not defined for negative numbers.\n");
                } else {
                    unsigned long long factorial = calculate_factorial(number);
                    printf("The factorial of %d is: %llu\n", number, factorial);
                }
                break;
            }
            case 4: {
                printf("Enter the base: ");
                scanf("%lf", &base);
                printf("Enter the exponent: ");
                scanf("%d", &exponent);
                double result = calculate_power(base, exponent);
                printf("%.2f raised to the power of %d is: %.2f\n", base, exponent, result);
                break;
            }
            case 5:
                printf("Thank you for using the Math Fun Program! Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please select a valid menu item.\n");
                break;
        }
        printf("\n");

    } while (option != 5);

    return 0;
}