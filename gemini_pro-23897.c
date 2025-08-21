//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: mathematical
// A Mathematical Ode to Prime Numbers

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// An auxiliary function to check if a number is prime
bool is_prime(long long int n) {
    for (long long int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

// A function to find the sum of all prime numbers below a given limit
long long int prime_sum(long long int limit) {
    long long int sum = 0;
    for (long long int i = 2; i < limit; i++) {
        if (is_prime(i)) sum += i;
    }
    return sum;
}

// A function to find the largest prime factor of a given number
long long int largest_prime_factor(long long int n) {
    long long int largest_prime = 1;
    for (long long int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            largest_prime = i;
        }
    }
    if (n > 1) largest_prime = n;
    return largest_prime;
}

// A function to find the greatest common divisor of two numbers
long long int gcd(long long int a, long long int b) {
    while (b != 0) {
        long long int temp = a;
        a = b;
        b = temp % b;
    }
    return a;
}

// A function to find the least common multiple of two numbers
long long int lcm(long long int a, long long int b) {
    return a * b / gcd(a, b);
}

// A function to find the nth Fibonacci number
long long int fibonacci(long long int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// A function to find the sum of the first n natural numbers
long long int natural_sum(long long int n) {
    return n * (n + 1) / 2;
}

// A function to find the sum of the first n odd numbers
long long int odd_sum(long long int n) {
    return n * n;
}

// A function to find the sum of the first n even numbers
long long int even_sum(long long int n) {
    return n * (n + 1);
}

// A function to find the factorial of a given number
long long int factorial(long long int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

int main() {
    // Testing the primality check
    printf("Is 7 prime? %s\n", is_prime(7) ? "Yes" : "No");
    printf("Is 12 prime? %s\n", is_prime(12) ? "Yes" : "No");

    // Testing the prime sum function
    printf("The sum of all prime numbers below 100 is %lld\n", prime_sum(100));

    // Testing the largest prime factor function
    printf("The largest prime factor of 144 is %lld\n", largest_prime_factor(144));

    // Testing the greatest common divisor function
    printf("The greatest common divisor of 12 and 18 is %lld\n", gcd(12, 18));

    // Testing the least common multiple function
    printf("The least common multiple of 9 and 12 is %lld\n", lcm(9, 12));

    // Testing the Fibonacci number function
    printf("The 10th Fibonacci number is %lld\n", fibonacci(10));

    // Testing the natural sum function
    printf("The sum of the first 10 natural numbers is %lld\n", natural_sum(10));

    // Testing the odd sum function
    printf("The sum of the first 10 odd numbers is %lld\n", odd_sum(10));

    // Testing the even sum function
    printf("The sum of the first 10 even numbers is %lld\n", even_sum(10));

    // Testing the factorial function
    printf("The factorial of 5 is %lld\n", factorial(5));

    return 0;
}