//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
const double PI = 3.14159265358979323846;
const double E = 2.71828182845904523536;

// Functions
double factorial(int n);
double erf(double x);
double integral(double (*f)(double), double a, double b, int n);

// Main function
int main() {
    // Evaluate the factorial of 10
    printf("Factorial of 10: %f\n", factorial(10));

    // Evaluate the error function at 0.5
    printf("Error function at 0.5: %f\n", erf(0.5));

    // Evaluate the definite integral of sin(x) from 0 to pi/2
    printf("Definite integral of sin(x) from 0 to pi/2: %f\n", integral(sin, 0, PI/2, 100));

    return 0;
}

// Calculate the factorial of a non-negative integer
double factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Calculate the error function using the Taylor series
double erf(double x) {
    double sum = 0;
    for (int i = 0; i < 100; i++) {
        sum += pow(-1, i) * pow(x, 2*i + 1) / factorial(2*i + 1);
    }
    return 2 / sqrt(PI) * sum;
}

// Calculate the definite integral of a function using the trapezoidal rule
double integral(double (*f)(double), double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 1; i < n; i++) {
        sum += f(a + i*h);
    }
    return h * (0.5 * f(a) + sum + 0.5 * f(b));
}