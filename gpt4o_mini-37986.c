//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

void displayMenu() {
    printf("Welcome to the Math Operations Program!\n");
    printf("1. Calculate Square of a Number\n");
    printf("2. Calculate Square Root of a Number\n");
    printf("3. Calculate Power of a Number\n");
    printf("4. Calculate Factorial of a Number\n");
    printf("5. Calculate Fibonacci Sequence\n");
    printf("6. Exit\n");
}

double calculateSquare(double number) {
    return number * number;
}

double calculateSquareRoot(double number) {
    if (number < 0) {
        printf("Error: Cannot calculate square root of a negative number.\n");
        return -1;
    }
    return sqrt(number);
}

double calculatePower(double base, double exponent) {
    return pow(base, exponent);
}

long long calculateFactorial(int number) {
    if (number < 0) {
        printf("Error: Cannot calculate factorial of a negative number.\n");
        return -1;
    }
    long long factorial = 1;
    for (int i = 1; i <= number; i++) {
        factorial *= i;
    }
    return factorial;
}

void calculateFibonacci(int terms) {
    if (terms <= 0) {
        printf("Error: Number of terms must be positive.\n");
        return;
    }
    long long fib[MAX_SIZE];
    fib[0] = 0;
    fib[1] = 1;
    printf("Fibonacci Sequence:\n");
    for (int i = 0; i < terms; i++) {
        printf("%lld ", fib[i]);
        if (i > 1) {
            fib[i] = fib[i - 1] + fib[i - 2];
        }
    }
    printf("\n");
}

int main() {
    int choice;
    double number, base, exponent;
    int factorialNumber, fibonacciTerms;

    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter an integer.\n");
            while(getchar() != '\n'); // clear invalid input
            continue;
        }

        switch(choice) {
            case 1:
                printf("Enter a number to calculate its square: ");
                scanf("%lf", &number);
                printf("Square of %.2f is %.2f\n", number, calculateSquare(number));
                break;
            case 2:
                printf("Enter a number to calculate its square root: ");
                scanf("%lf", &number);
                double sqrtResult = calculateSquareRoot(number);
                if (sqrtResult != -1) {
                    printf("Square root of %.2f is %.2f\n", number, sqrtResult);
                }
                break;
            case 3:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &base, &exponent);
                printf("%.2f raised to the power of %.2f is %.2f\n", base, exponent, calculatePower(base, exponent));
                break;
            case 4:
                printf("Enter a number to calculate its factorial: ");
                scanf("%d", &factorialNumber);
                long long factorialResult = calculateFactorial(factorialNumber);
                if (factorialResult != -1) {
                    printf("Factorial of %d is %lld\n", factorialNumber, factorialResult);
                }
                break;
            case 5:
                printf("Enter the number of terms for Fibonacci sequence: ");
                scanf("%d", &fibonacciTerms);
                calculateFibonacci(fibonacciTerms);
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
        printf("\n");
    }

    return 0;
}