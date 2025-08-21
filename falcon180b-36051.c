//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
long long int factorial(int num) {
    long long int result = 1;
    for (int i = 2; i <= num; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the nth term of the Fibonacci series
long long int fibonacci(int n) {
    if (n == 0 || n == 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the sum of the first n odd numbers
long long int sum_of_odds(int n) {
    long long int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 2 * i - 1;
    }
    return sum;
}

// Function to calculate the sum of the first n even numbers
long long int sum_of_evens(int n) {
    long long int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 2 * i;
    }
    return sum;
}

// Function to calculate the sum of the first n numbers in the Geometric series
long long int geometric_series_sum(int num, int n) {
    long long int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += pow(num, i);
    }
    return sum;
}

// Function to calculate the sum of the first n numbers in the Harmonic series
long long int harmonic_series_sum(int n) {
    long long int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += 1 / i;
    }
    return sum;
}

int main() {
    // Example usage of the above functions
    int n = 5;
    printf("Factorial of %d is %lld\n", n, factorial(n));
    printf("Fibonacci number at position %d is %lld\n", n, fibonacci(n));
    printf("Sum of the first %d odd numbers is %lld\n", n, sum_of_odds(n));
    printf("Sum of the first %d even numbers is %lld\n", n, sum_of_evens(n));
    printf("Sum of the first %d numbers in the Geometric series is %lld\n", n, geometric_series_sum(2, n));
    printf("Sum of the first %d numbers in the Harmonic series is %lld\n", n, harmonic_series_sum(n));

    return 0;
}