//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum of two numbers
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}

// Function to find the minimum of two numbers
int min(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

// Function to find the absolute value of a number
int abs(int a) {
    if (a < 0) {
        return -a;
    } else {
        return a;
    }
}

// Function to find the factorial of a number
int factorial(int a) {
    if (a == 0) {
        return 1;
    } else {
        return a * factorial(a - 1);
    }
}

// Function to find the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Function to find the least common multiple of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Function to find the sum of the digits of a number
int sumDigits(int a) {
    if (a == 0) {
        return 0;
    } else {
        return a % 10 + sumDigits(a / 10);
    }
}

// Function to find the number of digits in a number
int numDigits(int a) {
    if (a == 0) {
        return 0;
    } else {
        return 1 + numDigits(a / 10);
    }
}

// Function to find the reverse of a number
int reverse(int a) {
    if (a == 0) {
        return 0;
    } else {
        return (a % 10) * (int)pow(10, numDigits(a) - 1) + reverse(a / 10);
    }
}

// Function to find the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to find the nth Catalan number
int catalan(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += catalan(i) * catalan(n - i - 1);
        }
        return sum;
    }
}

// Function to find the nth Stirling number of the second kind
int stirling2(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            sum += (i - 1) * stirling2(n - i);
        }
        return sum;
    }
}

// Function to find the nth Bell number
int bell(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += bell(i) * stirling2(n - i);
        }
        return sum;
    }
}

int main() {
    printf("Maximum of 5 and 10 is %d\n", max(5, 10));
    printf("Minimum of 5 and 10 is %d\n", min(5, 10));
    printf("Absolute value of -5 is %d\n", abs(-5));
    printf("Factorial of 5 is %d\n", factorial(5));
    printf("Greatest common divisor of 12 and 18 is %d\n", gcd(12, 18));
    printf("Least common multiple of 12 and 18 is %d\n", lcm(12, 18));
    printf("Sum of the digits of 12345 is %d\n", sumDigits(12345));
    printf("Number of digits in 12345 is %d\n", numDigits(12345));
    printf("Reverse of 12345 is %d\n", reverse(12345));
    printf("5th Fibonacci number is %d\n", fibonacci(5));
    printf("5th Catalan number is %d\n", catalan(5));
    printf("5th Stirling number of the second kind is %d\n", stirling2(5));
    printf("5th Bell number is %d\n", bell(5));
    return 0;
}