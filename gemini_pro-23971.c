//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Function to calculate the least common multiple (LCM) of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0)
        return 1;
    return n * factorial(n - 1);
}

// Function to calculate the binomial coefficient
int binomial(int n, int k) {
    return factorial(n) / (factorial(k) * factorial(n - k));
}

// Function to calculate the sum of the first n natural numbers
int sum_of_natural_numbers(int n) {
    return (n * (n + 1)) / 2;
}

// Function to calculate the sum of the first n odd numbers
int sum_of_odd_numbers(int n) {
    return n * n;
}

// Function to calculate the sum of the first n even numbers
int sum_of_even_numbers(int n) {
    return n * (n + 1);
}

// Function to calculate the sum of the first n multiples of 3
int sum_of_multiples_of_3(int n) {
    return (3 * n * (n + 1)) / 2;
}

// Function to calculate the sum of the first n multiples of 5
int sum_of_multiples_of_5(int n) {
    return (5 * n * (n + 1)) / 2;
}

// Function to calculate the sum of the first n prime numbers
int sum_of_prime_numbers(int n) {
    int sum = 0;
    int count = 0;
    int i = 2;
    while (count < n) {
        int is_prime = 1;
        for (int j = 2; j <= i / 2; ++j) {
            if (i % j == 0) {
                is_prime = 0;
                break;
            }
        }
        if (is_prime) {
            sum += i;
            count++;
        }
        i++;
    }
    return sum;
}

// Function to calculate the sum of the first n Fibonacci numbers
int sum_of_fibonacci_numbers(int n) {
    int f[n + 1];
    f[0] = 0;
    f[1] = 1;
    for (int i = 2; i <= n; ++i) {
        f[i] = f[i - 1] + f[i - 2];
    }
    int sum = 0;
    for (int i = 0; i <= n; ++i) {
        sum += f[i];
    }
    return sum;
}

int main() {
    // Calculate the GCD of 12 and 18
    printf("GCD of 12 and 18: %d\n", gcd(12, 18));

    // Calculate the LCM of 12 and 18
    printf("LCM of 12 and 18: %d\n", lcm(12, 18));

    // Calculate the factorial of 5
    printf("Factorial of 5: %d\n", factorial(5));

    // Calculate the binomial coefficient of 10 and 5
    printf("Binomial coefficient of 10 and 5: %d\n", binomial(10, 5));

    // Calculate the sum of the first 10 natural numbers
    printf("Sum of the first 10 natural numbers: %d\n", sum_of_natural_numbers(10));

    // Calculate the sum of the first 10 odd numbers
    printf("Sum of the first 10 odd numbers: %d\n", sum_of_odd_numbers(10));

    // Calculate the sum of the first 10 even numbers
    printf("Sum of the first 10 even numbers: %d\n", sum_of_even_numbers(10));

    // Calculate the sum of the first 10 multiples of 3
    printf("Sum of the first 10 multiples of 3: %d\n", sum_of_multiples_of_3(10));

    // Calculate the sum of the first 10 multiples of 5
    printf("Sum of the first 10 multiples of 5: %d\n", sum_of_multiples_of_5(10));

    // Calculate the sum of the first 10 prime numbers
    printf("Sum of the first 10 prime numbers: %d\n", sum_of_prime_numbers(10));

    // Calculate the sum of the first 10 Fibonacci numbers
    printf("Sum of the first 10 Fibonacci numbers: %d\n", sum_of_fibonacci_numbers(10));

    return 0;
}