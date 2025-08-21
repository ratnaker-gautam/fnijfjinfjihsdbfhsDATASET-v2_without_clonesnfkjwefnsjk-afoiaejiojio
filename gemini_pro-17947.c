//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

// Function to calculate the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

// Function to calculate the least common multiple (LCM) of two numbers
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to find the nth prime number
int nth_prime(int n) {
    int count = 0;
    int number = 2;
    while (count < n) {
        if (is_prime(number)) {
            count++;
        }
        number++;
    }
    return number - 1;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    }
    return n * factorial(n - 1);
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

int main() {
    int a = 12;
    int b = 18;

    printf("GCD of %d and %d is %d\n", a, b, gcd(a, b));
    printf("LCM of %d and %d is %d\n", a, b, lcm(a, b));

    int n = 10;
    printf("The %dth prime number is %d\n", n, nth_prime(n));

    n = 5;
    printf("The factorial of %d is %d\n", n, factorial(n));

    n = 10;
    printf("The %dth Fibonacci number is %d\n", n, fibonacci(n));

    return 0;
}