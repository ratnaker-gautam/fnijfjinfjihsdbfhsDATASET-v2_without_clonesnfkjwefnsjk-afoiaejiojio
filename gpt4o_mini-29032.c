//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: random
#include <stdio.h>
#include <math.h>

#define MAX_NUMBERS 100

void displayMenu() {
    printf("\n--- Math Operations Menu ---\n");
    printf("1. Calculate Square\n");
    printf("2. Calculate Square Root\n");
    printf("3. Calculate Power\n");
    printf("4. Calculate Factorial\n");
    printf("5. Generate Fibonacci Series\n");
    printf("6. Exit\n");
    printf("----------------------------\n");
    printf("Enter your choice: ");
}

double calculateSquare(double num) {
    return num * num;
}

double calculateSquareRoot(double num) {
    if (num < 0) {
        printf("Error: Square root of negative number is not defined.\n");
        return -1;
    }
    return sqrt(num);
}

double calculatePower(double base, double exponent) {
    return pow(base, exponent);
}

unsigned long long calculateFactorial(int num) {
    if (num < 0) {
        printf("Error: Factorial of negative number is not defined.\n");
        return 0;
    }
    unsigned long long result = 1;
    for (int i = 1; i <= num; i++) {
        result *= i;
    }
    return result;
}

void generateFibonacci(int n) {
    if (n <= 0) {
        printf("Error: Number of terms must be greater than 0.\n");
        return;
    }
    
    long long fib[MAX_NUMBERS];
    fib[0] = 0;
    if (n > 1) {
        fib[1] = 1;
    }
    
    printf("Fibonacci Series:\n");
    printf("%lld ", fib[0]);
    if (n > 1) {
        printf("%lld ", fib[1]);
    }
    
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
        printf("%lld ", fib[i]);
    }
    
    printf("\n");
}

int main() {
    int choice;
    double num, base, exponent;
    int factorialNum, fibonacciTerms;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a number to find its square: ");
                scanf("%lf", &num);
                printf("Square of %.2f is %.2f\n", num, calculateSquare(num));
                break;
            case 2:
                printf("Enter a number to find its square root: ");
                scanf("%lf", &num);
                double sqrtResult = calculateSquareRoot(num);
                if (sqrtResult != -1) {
                    printf("Square root of %.2f is %.2f\n", num, sqrtResult);
                }
                break;
            case 3:
                printf("Enter base: ");
                scanf("%lf", &base);
                printf("Enter exponent: ");
                scanf("%lf", &exponent);
                printf("%.2f raised to the power of %.2f is %.2f\n", base, exponent, calculatePower(base, exponent));
                break;
            case 4:
                printf("Enter a number to find its factorial: ");
                scanf("%d", &factorialNum);
                printf("Factorial of %d is %llu\n", factorialNum, calculateFactorial(factorialNum));
                break;
            case 5:
                printf("Enter the number of terms in Fibonacci series to generate: ");
                scanf("%d", &fibonacciTerms);
                generateFibonacci(fibonacciTerms);
                break;
            case 6:
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}