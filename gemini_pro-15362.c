//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

// Function to check if a number is prime
bool is_prime(int n) {
    if (n < 2) {
        return false;
    } else if (n == 2) {
        return true;
    } else {
        for (int i = 2; i <= sqrt(n); i++) {
            if (n % i == 0) {
                return false;
            }
        }
        return true;
    }
}

// Function to find the nth prime number
int nth_prime(int n) {
    int count = 0;
    int i = 2;
    while (count < n) {
        if (is_prime(i)) {
            count++;
        }
        i++;
    }
    return i - 1;
}

// Main function
int main() {
    // Calculate the factorial of 5
    int factorial_result = factorial(5);
    printf("The factorial of 5 is %d\n", factorial_result);

    // Calculate the 10th Fibonacci number
    int fibonacci_result = fibonacci(10);
    printf("The 10th Fibonacci number is %d\n", fibonacci_result);

    // Calculate the greatest common divisor of 12 and 18
    int gcd_result = gcd(12, 18);
    printf("The greatest common divisor of 12 and 18 is %d\n", gcd_result);

    // Calculate the least common multiple of 12 and 18
    int lcm_result = lcm(12, 18);
    printf("The least common multiple of 12 and 18 is %d\n", lcm_result);

    // Check if 13 is prime
    bool is_prime_result = is_prime(13);
    printf("Is 13 prime? %s\n", is_prime_result ? "Yes" : "No");

    // Find the 100th prime number
    int nth_prime_result = nth_prime(100);
    printf("The 100th prime number is %d\n", nth_prime_result);

    return 0;
}