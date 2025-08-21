//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of data points
#define N 100

// Define the function to be fitted
double f(double x) {
    return 2 * sin(x);
}

// Define the function to calculate the error
double error(double x, double y, double a, double b) {
    return y - (a + b * x);
}

int main() {

    // Generate random data points
    double x[N], y[N];
    for (int i = 0; i < N; i++) {
        x[i] = rand() % 100;
        y[i] = f(x[i]) + rand() % 10 - 5;
    }

    // Initialize the coefficients
    double a, b;
    a = 0;
    b = 0;

    // Perform the linear regression
    for (int i = 0; i < N; i++) {
        a += x[i] * y[i];
        b += y[i];
    }
    a /= N;
    b /= N;

    // Calculate the root mean square error
    double rmse = 0;
    for (int i = 0; i < N; i++) {
        rmse += pow(error(x[i], y[i], a, b), 2);
    }
    rmse = sqrt(rmse / N);

    // Print the results
    printf("Coefficients: a = %lf, b = %lf\n", a, b);
    printf("Root mean square error: %lf\n", rmse);

    return 0;
}