//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: ultraprecise
#include <stdio.h>

// Compute the sum of the first n natural numbers using recursion.
int sum_of_naturals(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n + sum_of_naturals(n - 1);
    }
}

// Compute the factorial of a non-negative integer n using recursion.
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Compute the nth Fibonacci number using recursion.
int fibonacci(int n) {
    if (n == 0 || n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Compute the greatest common divisor of two non-negative integers using recursion.
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Compute the nth term of the Lucas sequence using recursion.
int lucas(int n) {
    if (n == 0) {
        return 2;
    } else if (n == 1) {
        return 1;
    } else {
        return lucas(n - 1) + lucas(n - 2);
    }
}

// Compute the nth term of the Tribonacci sequence using recursion.
int tribonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else if (n == 2) {
        return 1;
    } else {
        return tribonacci(n - 1) + tribonacci(n - 2) + tribonacci(n - 3);
    }
}

// Compute the nth term of the Pell sequence using recursion.
int pell(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return 2 * pell(n - 1) + pell(n - 2);
    }
}

// Compute the nth term of the Jacobsthal sequence using recursion.
int jacobsthal(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return jacobsthal(n - 1) + 2 * jacobsthal(n - 2);
    }
}

// Compute the nth term of the Catalan sequence using recursion.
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

// Compute the nth term of the Bell number sequence using recursion.
int bell(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += bell(i) * stirling(n - i - 1);
        }
        return sum;
    }
}

// Compute the nth term of the Stirling number of the second kind using recursion.
int stirling(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += stirling(i) * (i + 1)^n;
        }
        return sum;
    }
}

int main() {
    printf("The sum of the first 10 natural numbers is %d.\n", sum_of_naturals(10));
    printf("The factorial of 5 is %d.\n", factorial(5));
    printf("The 10th Fibonacci number is %d.\n", fibonacci(10));
    printf("The greatest common divisor of 12 and 18 is %d.\n", gcd(12, 18));
    printf("The 10th term of the Lucas sequence is %d.\n", lucas(10));
    printf("The 10th term of the Tribonacci sequence is %d.\n", tribonacci(10));
    printf("The 10th term of the Pell sequence is %d.\n", pell(10));
    printf("The 10th term of the Jacobsthal sequence is %d.\n", jacobsthal(10));
    printf("The 10th term of the Catalan sequence is %d.\n", catalan(10));
    printf("The 10th term of the Bell number sequence is %d.\n", bell(10));
    printf("The 10th term of the Stirling number of the second kind is %d.\n", stirling(10));
    return 0;
}