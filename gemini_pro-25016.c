//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Define a function to calculate the factorial of a number
    int factorial(int n) {
        if (n == 0) {
            return 1;
        } else {
            return n * factorial(n - 1);
        }
    }

    // Define a function to calculate the sum of the digits of a number
    int sum_of_digits(int n) {
        if (n == 0) {
            return 0;
        } else {
            return n % 10 + sum_of_digits(n / 10);
        }
    }

    // Define a function to calculate the greatest common divisor of two numbers
    int gcd(int a, int b) {
        if (b == 0) {
            return a;
        } else {
            return gcd(b, a % b);
        }
    }

    // Define a function to calculate the least common multiple of two numbers
    int lcm(int a, int b) {
        return a * b / gcd(a, b);
    }

    // Define a function to calculate the prime factors of a number
    int* prime_factors(int n, int* size) {
        int* factors = malloc(sizeof(int) * n);
        int i = 2;
        int j = 0;
        while (i <= n) {
            if (n % i == 0) {
                factors[j++] = i;
                n /= i;
            } else {
                i++;
            }
        }
        *size = j;
        return factors;
    }

    // Define a function to check if a number is prime
    int is_prime(int n) {
        if (n <= 1) {
            return 0;
        }
        for (int i = 2; i <= sqrt(n); i++) {
            if (n % i == 0) {
                return 0;
            }
        }
        return 1;
    }

    // Define a function to find the nth prime number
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

    // Define a function to calculate the Fibonacci sequence
    int* fibonacci(int n, int* size) {
        int* sequence = malloc(sizeof(int) * n);
        sequence[0] = 0;
        sequence[1] = 1;
        for (int i = 2; i < n; i++) {
            sequence[i] = sequence[i - 1] + sequence[i - 2];
        }
        *size = n;
        return sequence;
    }

    // Define a function to calculate the binomial coefficient
    int binomial_coefficient(int n, int k) {
        if (k == 0 || k == n) {
            return 1;
        } else {
            return binomial_coefficient(n - 1, k - 1) + binomial_coefficient(n - 1, k);
        }
    }

    // Define a function to calculate the Catalan numbers
    int catalan(int n) {
        if (n == 0) {
            return 1;
        } else {
            int sum = 0;
            for (int i = 0; i < n; i++) {
                sum += binomial_coefficient(n, i) * catalan(i) * catalan(n - i - 1);
            }
            return sum;
        }
    }

    // Test the functions
    printf("Factorial of 5: %d\n", factorial(5));
    printf("Sum of digits of 12345: %d\n", sum_of_digits(12345));
    printf("GCD of 12 and 18: %d\n", gcd(12, 18));
    printf("LCM of 12 and 18: %d\n", lcm(12, 18));
    int size;
    int* factors = prime_factors(12345, &size);
    printf("Prime factors of 12345: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", factors[i]);
    }
    printf("\n");
    free(factors);
    printf("Is 7 prime: %d\n", is_prime(7));
    printf("10th prime number: %d\n", nth_prime(10));
    int* sequence = fibonacci(10, &size);
    printf("Fibonacci sequence of length 10: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", sequence[i]);
    }
    printf("\n");
    free(sequence);
    printf("Binomial coefficient (10, 5): %d\n", binomial_coefficient(10, 5));
    printf("Catalan number of 5: %d\n", catalan(5));

    return 0;
}