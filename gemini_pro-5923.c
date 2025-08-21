//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: recursive
#include <stdio.h>

// Recursive function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Recursive function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Recursive function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sumOfDigits(n / 10);
    }
}

// Recursive function to calculate the reverse of a number
int reverseNumber(int n) {
    if (n == 0) {
        return 0;
    } else {
        return (n % 10) * 10 + reverseNumber(n / 10);
    }
}

// Recursive function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Recursive function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Recursive function to calculate the nth term of the geometric series
double geometricSeries(int n, double a, double r) {
    if (n == 0) {
        return a;
    } else {
        return geometricSeries(n - 1, a, r) * r;
    }
}

// Recursive function to calculate the sum of the first n natural numbers
int sumOfNaturalNumbers(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n + sumOfNaturalNumbers(n - 1);
    }
}

// Recursive function to calculate the product of the first n natural numbers
int productOfNaturalNumbers(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * productOfNaturalNumbers(n - 1);
    }
}

// Recursive function to calculate the nth power of a number
int power(int base, int exponent) {
    if (exponent == 0) {
        return 1;
    } else {
        return base * power(base, exponent - 1);
    }
}

int main() {
    // Print the first 10 Fibonacci numbers
    printf("First 10 Fibonacci numbers: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Print the factorial of 5
    printf("Factorial of 5: %d\n", factorial(5));

    // Print the sum of the digits of 12345
    printf("Sum of the digits of 12345: %d\n", sumOfDigits(12345));

    // Print the reverse of 12345
    printf("Reverse of 12345: %d\n", reverseNumber(12345));

    // Print the greatest common divisor of 12 and 18
    printf("Greatest common divisor of 12 and 18: %d\n", gcd(12, 18));

    // Print the least common multiple of 12 and 18
    printf("Least common multiple of 12 and 18: %d\n", lcm(12, 18));

    // Print the nth term of the geometric series with a = 2, r = 3, and n = 5
    printf("Nth term of the geometric series with a = 2, r = 3, and n = 5: %f\n", geometricSeries(5, 2, 3));

    // Print the sum of the first 10 natural numbers
    printf("Sum of the first 10 natural numbers: %d\n", sumOfNaturalNumbers(10));

    // Print the product of the first 10 natural numbers
    printf("Product of the first 10 natural numbers: %d\n", productOfNaturalNumbers(10));

    // Print the 5th power of 2
    printf("5th power of 2: %d\n", power(2, 5));

    return 0;
}