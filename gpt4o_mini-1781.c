//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to demonstrate various mathematical functions
void demonstrate_math_functions() {
    double num;
    
    printf("Enter a number: ");
    scanf("%lf", &num);

    printf("\nMathematical Operations on %.2lf\n", num);
    printf("Square: %.2lf\n", pow(num, 2));
    printf("Square Root: %.2lf\n", sqrt(num));
    printf("Cube: %.2lf\n", pow(num, 3));
    printf("Natural Logarithm (ln): %.2lf\n", log(num));
    printf("Base 10 Logarithm (log10): %.2lf\n", log10(num));
    printf("Sine: %.2lf\n", sin(num));
    printf("Cosine: %.2lf\n", cos(num));
    printf("Tangent: %.2lf\n", tan(num));
}

// Function to calculate the factorial of a number
unsigned long long factorial(int n) {
    if (n < 0) return 0; // No factorial for negative numbers
    if (n == 0 || n == 1) return 1;
    return n * factorial(n - 1);
}

// Function to display the Fibonacci series up to a given count
void fibonacci_series(int count) {
    int t1 = 0, t2 = 1, nextTerm;
    
    printf("\nFibonacci Series: ");
    for (int i = 1; i <= count; ++i) {
        printf("%d, ", t1);
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
    }
}

// Function to demonstrate the concept of prime numbers
void prime_number_check(int number) {
    int flag = 0;

    if (number == 0 || number == 1) {
        printf("%d is neither prime nor composite.\n", number);
        return;
    }

    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            flag = 1;
            break;
        }
    }

    if (flag == 0) {
        printf("%d is a prime number.\n", number);
    } else {
        printf("%d is not a prime number.\n", number);
    }
}

// Function to calculate the greatest common divisor (GCD)
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// The main function
int main() {
    int choice, n, m;

    do {
        printf("\n--- Math Functions Menu ---\n");
        printf("1. Demonstrate Basic Math Functions\n");
        printf("2. Calculate Factorial\n");
        printf("3. Display Fibonacci Series\n");
        printf("4. Check Prime Number\n");
        printf("5. Calculate GCD\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                demonstrate_math_functions();
                break;
            case 2:
                printf("Enter a non-negative integer: ");
                scanf("%d", &n);
                printf("Factorial of %d is %llu.\n", n, factorial(n));
                break;
            case 3:
                printf("Enter the number of terms for Fibonacci Series: ");
                scanf("%d", &n);
                fibonacci_series(n);
                break;
            case 4:
                printf("Enter an integer to check if it is prime: ");
                scanf("%d", &n);
                prime_number_check(n);
                break;
            case 5:
                printf("Enter two integers to find GCD: ");
                scanf("%d %d", &n, &m);
                printf("GCD of %d and %d is %d.\n", n, m, gcd(n, m));
                break;
            case 6:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    } while (choice != 6);

    return 0;
}