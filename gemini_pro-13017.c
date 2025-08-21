//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: scientific
#include <stdio.h>
#include <math.h>

// Calculate the nth Fibonacci number using recursion.
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Calculate the nth term of the geometric sequence a, ar, ar^2, ... ar^(n-1).
double geometric_sequence(double a, double r, int n) {
    if (n == 0) {
        return a;
    } else {
        return a * pow(r, n - 1);
    }
}

// Calculate the sum of the first n positive integers using recursion.
int sum_of_integers(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n + sum_of_integers(n - 1);
    }
}

// Calculate the factorial of a non-negative integer n using recursion.
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Calculate the greatest common divisor (GCD) of two non-negative integers a and b using recursion.
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Calculate the least common multiple (LCM) of two non-negative integers a and b using recursion.
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

// Calculate the binomial coefficient (n choose k) using recursion.
int binomial_coefficient(int n, int k) {
    if (k == 0 || k == n) {
        return 1;
    } else {
        return binomial_coefficient(n - 1, k - 1) + binomial_coefficient(n - 1, k);
    }
}

// Calculate the nth term of the harmonic series 1 + 1/2 + 1/3 + ... + 1/n using recursion.
double harmonic_series(int n) {
    if (n == 1) {
        return 1.0;
    } else {
        return 1.0 / n + harmonic_series(n - 1);
    }
}

// Calculate the nth term of the alternating harmonic series 1 - 1/2 + 1/3 - ... + (-1)^(n-1)/n using recursion.
double alternating_harmonic_series(int n) {
    if (n == 1) {
        return 1.0;
    } else if (n % 2 == 0) {
        return -1.0 / n + alternating_harmonic_series(n - 1);
    } else {
        return 1.0 / n + alternating_harmonic_series(n - 1);
    }
}

int main() {
    // Print the first 10 Fibonacci numbers.
    printf("The first 10 Fibonacci numbers are:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Print the first 10 terms of the geometric sequence with a = 2 and r = 3.
    printf("The first 10 terms of the geometric sequence with a = 2 and r = 3 are:\n");
    for (int i = 0; i < 10; i++) {
        printf("%.2f ", geometric_sequence(2.0, 3.0, i));
    }
    printf("\n");

    // Print the sum of the first 10 positive integers.
    printf("The sum of the first 10 positive integers is: %d\n", sum_of_integers(10));

    // Print the factorial of 10.
    printf("The factorial of 10 is: %d\n", factorial(10));

    // Print the GCD of 12 and 18.
    printf("The GCD of 12 and 18 is: %d\n", gcd(12, 18));

    // Print the LCM of 12 and 18.
    printf("The LCM of 12 and 18 is: %d\n", lcm(12, 18));

    // Print the binomial coefficient (10 choose 5).
    printf("The binomial coefficient (10 choose 5) is: %d\n", binomial_coefficient(10, 5));

    // Print the 10th term of the harmonic series.
    printf("The 10th term of the harmonic series is: %.4f\n", harmonic_series(10));

    // Print the 10th term of the alternating harmonic series.
    printf("The 10th term of the alternating harmonic series is: %.4f\n", alternating_harmonic_series(10));

    return 0;
}