//Falcon-180B DATASET v1.0 Category: System administration ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations for the bisection method
#define MAX_ITERATIONS 100

// Define the tolerance for the bisection method
#define TOLERANCE 0.0001

// Define the function to find the root of
double f(double x) {
    return pow(x, 3) - 2 * x - 5;
}

// Perform the bisection method to find the root of the function
double bisection(double a, double b, double tol) {
    double c;
    int iter = 0;
    while (iter < MAX_ITERATIONS) {
        c = (a + b) / 2;
        if (fabs(f(c)) < tol) {
            // Root found
            return c;
        } else if (f(a) * f(c) < 0) {
            // Root is in the left interval
            b = c;
        } else {
            // Root is in the right interval
            a = c;
        }
        iter++;
    }
    // Maximum number of iterations reached
    return -1;
}

int main() {
    double a, b, root;
    int iter;
    double tol = TOLERANCE;

    // Get the interval from the user
    printf("Enter the left endpoint of the interval: ");
    scanf("%lf", &a);
    printf("Enter the right endpoint of the interval: ");
    scanf("%lf", &b);

    // Perform the bisection method
    root = bisection(a, b, tol);
    iter = MAX_ITERATIONS;

    // Print the result
    if (root == -1) {
        printf("Maximum number of iterations reached.\n");
    } else {
        printf("The root is at x = %lf and was found in %d iterations.\n", root, iter);
    }
    return 0;
}