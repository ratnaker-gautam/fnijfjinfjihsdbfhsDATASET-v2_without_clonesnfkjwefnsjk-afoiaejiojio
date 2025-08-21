//Code Llama-13B DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100
#define K 10

int main() {
    int i, j;
    double x[N], y[N], x_mean, x_var, y_mean, y_var, r, r2;

    // Generate random data
    for (i = 0; i < N; i++) {
        x[i] = (double)rand() / RAND_MAX;
        y[i] = (double)rand() / RAND_MAX;
    }

    // Calculate means and variances
    x_mean = 0;
    y_mean = 0;
    x_var = 0;
    y_var = 0;
    for (i = 0; i < N; i++) {
        x_mean += x[i];
        y_mean += y[i];
        x_var += x[i] * x[i];
        y_var += y[i] * y[i];
    }
    x_mean /= N;
    y_mean /= N;
    x_var /= N;
    y_var /= N;

    // Calculate correlation coefficient
    r = 0;
    for (i = 0; i < N; i++) {
        r += (x[i] - x_mean) * (y[i] - y_mean);
    }
    r /= sqrt(x_var * y_var);

    // Calculate regression coefficients
    double a, b;
    a = r * y_var / x_var;
    b = y_mean - a * x_mean;

    // Print results
    printf("Correlation coefficient: %f\n", r);
    printf("Regression coefficients: a = %f, b = %f\n", a, b);

    return 0;
}