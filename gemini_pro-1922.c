//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int num) {
    int result = 1;
    for (int i = 1; i <= num; i++) {
        result *= i;
    }
    return result;
}

// Function to calculate the binomial coefficient
long int binomial_coefficient(int n, int k) {
    return factorial(n) / (factorial(k) * factorial(n - k));
}

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to calculate the least common multiple
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    // Calculate the factorial of a number
    int num = 5;
    printf("Factorial of %d: %d\n", num, factorial(num));

    // Calculate the binomial coefficient
    int n = 10;
    int k = 4;
    printf("Binomial coefficient (%d, %d): %ld\n", n, k, binomial_coefficient(n, k));

    // Calculate the greatest common divisor
    int a = 12;
    int b = 18;
    printf("Greatest common divisor (%d, %d): %d\n", a, b, gcd(a, b));

    // Calculate the least common multiple
    printf("Least common multiple (%d, %d): %d\n", a, b, lcm(a, b));

    // Check if a number is prime
    num = 13;
    printf("%d is %s\n", num, is_prime(num) ? "prime" : "not prime");

    return 0;
}