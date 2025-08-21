//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the binomial coefficient
int binomialCoefficient(int n, int k) {
    if (k == 0 || k == n) {
        return 1;
    } else {
        return binomialCoefficient(n - 1, k - 1) + binomialCoefficient(n - 1, k);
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

// Function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sumOfDigits(n / 10);
    }
}

// Function to calculate the number of digits in a number
int numberOfDigits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return 1 + numberOfDigits(n / 10);
    }
}

// Function to calculate the nth prime number
int nthPrime(int n) {
    int count = 0;
    int i = 2;
    while (count < n) {
        int isPrime = 1;
        for (int j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                isPrime = 0;
                break;
            }
        }
        if (isPrime) {
            count++;
        }
        i++;
    }
    return i - 1;
}

// Function to calculate the sum of the first n prime numbers
int sumOfFirstNPrimes(int n) {
    int sum = 0;
    int count = 0;
    int i = 2;
    while (count < n) {
        int isPrime = 1;
        for (int j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                isPrime = 0;
                break;
            }
        }
        if (isPrime) {
            sum += i;
            count++;
        }
        i++;
    }
    return sum;
}

// Function to calculate the product of the first n prime numbers
int productOfFirstNPrimes(int n) {
    int product = 1;
    int count = 0;
    int i = 2;
    while (count < n) {
        int isPrime = 1;
        for (int j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                isPrime = 0;
                break;
            }
        }
        if (isPrime) {
            product *= i;
            count++;
        }
        i++;
    }
    return product;
}

int main() {
    // Print the factorial of 5
    printf("The factorial of 5 is: %d\n", factorial(5));

    // Print the binomial coefficient of (5, 2)
    printf("The binomial coefficient of (5, 2) is: %d\n", binomialCoefficient(5, 2));

    // Print the nth Fibonacci number
    printf("The 10th Fibonacci number is: %d\n", fibonacci(10));

    // Print the greatest common divisor of 12 and 18
    printf("The greatest common divisor of 12 and 18 is: %d\n", gcd(12, 18));

    // Print the least common multiple of 12 and 18
    printf("The least common multiple of 12 and 18 is: %d\n", lcm(12, 18));

    // Print the sum of the digits of 12345
    printf("The sum of the digits of 12345 is: %d\n", sumOfDigits(12345));

    // Print the number of digits in 12345
    printf("The number of digits in 12345 is: %d\n", numberOfDigits(12345));

    // Print the nth prime number
    printf("The 10th prime number is: %d\n", nthPrime(10));

    // Print the sum of the first n prime numbers
    printf("The sum of the first 10 prime numbers is: %d\n", sumOfFirstNPrimes(10));

    // Print the product of the first n prime numbers
    printf("The product of the first 10 prime numbers is: %d\n", productOfFirstNPrimes(10));

    return 0;
}