//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the digits of a number
int sum_of_digits(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

// Function to check if a number is a prime number
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; ++i) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to find the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to find the least common multiple of two numbers
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

int main() {
    // Calculate the factorial of 5
    int factorial_of_5 = factorial(5);
    printf("The factorial of 5 is: %d\n", factorial_of_5);

    // Calculate the sum of the digits of 12345
    int sum_of_digits_of_12345 = sum_of_digits(12345);
    printf("The sum of the digits of 12345 is: %d\n", sum_of_digits_of_12345);

    // Check if 17 is a prime number
    int is_17_prime = is_prime(17);
    if (is_17_prime) {
        printf("17 is a prime number.\n");
    } else {
        printf("17 is not a prime number.\n");
    }

    // Find the greatest common divisor of 12 and 18
    int gcd_of_12_and_18 = gcd(12, 18);
    printf("The greatest common divisor of 12 and 18 is: %d\n", gcd_of_12_and_18);

    // Find the least common multiple of 4 and 6
    int lcm_of_4_and_6 = lcm(4, 6);
    printf("The least common multiple of 4 and 6 is: %d\n", lcm_of_4_and_6);

    return 0;
}