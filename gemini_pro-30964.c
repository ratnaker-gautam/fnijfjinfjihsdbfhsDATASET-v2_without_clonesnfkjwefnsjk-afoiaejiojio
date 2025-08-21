//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the first n natural numbers
int sum_of_natural_numbers(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n + sum_of_natural_numbers(n - 1);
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

// Function to calculate the greatest common divisor of two numbers using Euclid's algorithm
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Function to calculate the nth prime number
int nth_prime(int n) {
    int i, count = 0, num = 2;
    while (count < n) {
        for (i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                break;
            }
        }
        if (i > sqrt(num)) {
            count++;
        }
        num++;
    }
    return num - 1;
}

// Function to check if a number is prime
int is_prime(int n) {
    int i;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to calculate the sum of the digits of a number
int sum_of_digits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sum_of_digits(n / 10);
    }
}

// Function to calculate the product of the digits of a number
int product_of_digits(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n % 10 * product_of_digits(n / 10);
    }
}

int main() {
    // Example usage of the functions
    printf("Factorial of 5: %d\n", factorial(5));
    printf("Sum of the first 10 natural numbers: %d\n", sum_of_natural_numbers(10));
    printf("10th Fibonacci number: %d\n", fibonacci(10));
    printf("GCD of 12 and 18: %d\n", gcd(12, 18));
    printf("LCM of 12 and 18: %d\n", lcm(12, 18));
    printf("10th prime number: %d\n", nth_prime(10));
    printf("Is 17 prime: %d\n", is_prime(17));
    printf("Sum of the digits of 12345: %d\n", sum_of_digits(12345));
    printf("Product of the digits of 12345: %d\n", product_of_digits(12345));
    return 0;
}