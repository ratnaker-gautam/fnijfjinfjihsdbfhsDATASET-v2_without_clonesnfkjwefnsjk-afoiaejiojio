//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N], w[N];
    double sum = 0;
    int i;

    // Generate input signal
    for (i = 0; i < N; i++) {
        x[i] = (double)i / N;
        y[i] = sin(2 * PI * x[i]);
    }

    // Calculate window function
    for (i = 0; i < N; i++) {
        w[i] = 0.5 - 0.5 * cos(2 * PI * i / N);
    }

    // Apply window function
    for (i = 0; i < N; i++) {
        y[i] *= w[i];
        sum += y[i];
    }

    // Calculate power
    for (i = 0; i < N; i++) {
        y[i] = y[i] * y[i];
    }

    // Calculate average power
    sum /= N;

    // Print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", x[i]);
    }
    printf("\n");

    printf("Windowed signal:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", y[i]);
    }
    printf("\n");

    printf("Average power: %lf\n", sum);

    return 0;
}