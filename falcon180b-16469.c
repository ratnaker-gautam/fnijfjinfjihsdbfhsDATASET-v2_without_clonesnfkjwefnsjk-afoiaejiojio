//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define a mathematical function
double function(double x) {
    return x * x * x - 4 * x * x + 2 * x - 1;
}

// Define a derivative function
double derivative(double x) {
    return 3 * x * x - 8 * x + 2;
}

// Define a numerical integration function
double integrate(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 0; i <= n; i++) {
        double x = a + i * h;
        sum += function(x) * h;
    }
    return sum;
}

// Define a root-finding function
double find_root(double a, double b, double tol, int max_iter) {
    double x = a;
    double dx = derivative(a);
    int iter = 0;
    while (fabs(dx) > tol && iter < max_iter) {
        dx = derivative(x);
        double ddx = derivative(dx);
        x -= dx / ddx;
        iter++;
    }
    return x;
}

int main() {
    // Define the interval of integration
    double a = -1;
    double b = 1;

    // Define the tolerance and maximum number of iterations for root-finding
    double tol = 1e-6;
    int max_iter = 100;

    // Find the root of the mathematical function
    double root = find_root(a, b, tol, max_iter);

    // Integrate the mathematical function over the interval
    double integral = integrate(a, b, 1000);

    // Print the results
    printf("The root of the function is %.4f\n", root);
    printf("The integral of the function is %.4f\n", integral);

    return 0;
}