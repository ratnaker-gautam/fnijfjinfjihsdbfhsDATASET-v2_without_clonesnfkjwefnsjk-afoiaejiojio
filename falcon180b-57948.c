//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations for the Newton-Raphson method
#define MAX_ITERATIONS 1000

// Define the tolerance for the Newton-Raphson method
#define TOLERANCE 0.0001

// Define the function to be solved using the Newton-Raphson method
double f(double x) {
    return x*x*x - 2;
}

// Define the derivative of the function to be solved using the Newton-Raphson method
double df(double x) {
    return 3*x*x;
}

// Define the Newton-Raphson method function
double newton_raphson(double x0, double x1, int num_iterations) {
    double xn = x0;
    double xn1;
    int i;

    for (i = 0; i < num_iterations; i++) {
        xn1 = xn - f(xn)/df(xn);
        if (fabs(xn1 - xn) < TOLERANCE) {
            return xn1;
        }
        xn = xn1;
    }

    return xn;
}

// Define the main function
int main() {
    double x0, x1, x2;

    // Define the initial guess for the root
    x0 = 1;

    // Define the bounds for the root
    x1 = 0;
    x2 = 2;

    // Call the Newton-Raphson method function to find the root
    double root = newton_raphson(x0, x1, MAX_ITERATIONS);

    // Print the results
    printf("Root: %.6f\n", root);
    printf("Iterations: %d\n", MAX_ITERATIONS);

    return 0;
}