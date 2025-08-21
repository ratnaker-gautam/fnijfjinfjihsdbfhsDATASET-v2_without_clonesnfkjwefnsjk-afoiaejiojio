//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
unsigned long long factorial(int n) {
    if (n < 0) return 0; // Factorial is not defined for negative numbers
    if (n == 0) return 1; // 0! is 1
    unsigned long long result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the n-th Fibonacci number
unsigned long long fibonacci(int n) {
    if (n < 0) return 0; // Fibonacci is not defined for negative numbers
    if (n == 0) return 0;
    if (n == 1) return 1;

    unsigned long long a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

// Function to calculate the value of pi using the Leibniz formula
double calculate_pi(int terms) {
    double pi = 0.0;
    for (int i = 0; i < terms; i++) {
        pi += (i % 2 == 0 ? 1.0 : -1.0) / (2 * i + 1);
    }
    return pi * 4; // Multiply by 4 to get the final value of pi
}

// Function to calculate the power of a number
double power(double base, int exp) {
    if (exp == 0) return 1; // Base case
    double result = 1.0;
    for (int i = 0; i < abs(exp); i++) {
        result *= base;
    }
    return exp < 0 ? 1.0 / result : result; // Handle negative exponent
}

// Function to print a scientific report of various mathematical calculations
void print_scientific_report(int n_fib, int n_fact, int pi_terms, double base, int exp) {
    printf("Scientific Report\n");
    printf("==================\n");

    // Fibonacci
    printf("Fibonacci Calculation:\n");
    for (int i = 0; i <= n_fib; i++) {
        printf("Fibonacci(%d) = %llu\n", i, fibonacci(i));
    }

    // Factorial
    printf("\nFactorial Calculation:\n");
    for (int i = 0; i <= n_fact; i++) {
        printf("%d! = %llu\n", i, factorial(i));
    }

    // Pi Calculation
    double pi = calculate_pi(pi_terms);
    printf("\nCalculated value of Pi using %d terms: %.12f\n", pi_terms, pi);

    // Power Calculation
    double result = power(base, exp);
    printf("\nResult of %.2f^%d = %.12f\n", base, exp, result);

    printf("\nEnd of Report\n");
}

int main() {
    int max_fibonacci = 10; // Highest Fibonacci number to calculate
    int max_factorial = 10; // Highest factorial to calculate
    int pi_terms = 100000;  // Number of terms to use for Pi calculation
    double base = 2.0;      // Base for power calculation
    int exponent = 3;       // Exponent for power calculation

    print_scientific_report(max_fibonacci, max_factorial, pi_terms, base, exponent);

    return 0;
}