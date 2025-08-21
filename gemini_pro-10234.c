//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <limits.h>

#ifdef __SSE2__
#include <xmmintrin.h>
#endif

#ifdef __AVX__
#include <immintrin.h>
#endif

#define ALIGNED __attribute__((aligned(16)))

// Vectorized function to compute the dot product of two vectors
float dot_product(float *x, float *y, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += x[i] * y[i];
    }
    return sum;
}

// Vectorized function to compute the Euclidean distance between two vectors
float euclidean_distance(float *x, float *y, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += (x[i] - y[i]) * (x[i] - y[i]);
    }
    return sqrtf(sum);
}

// Vectorized function to compute the mean of a vector
float mean(float *x, int n) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += x[i];
    }
    return sum / n;
}

// Vectorized function to compute the variance of a vector
float variance(float *x, int n) {
    float mu = mean(x, n);
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += (x[i] - mu) * (x[i] - mu);
    }
    return sum / (n - 1);
}

// Vectorized function to compute the standard deviation of a vector
float standard_deviation(float *x, int n) {
    return sqrtf(variance(x, n));
}

// Main function to test the vectorized functions
int main() {
    // Create two aligned arrays of floats
    ALIGNED float x[100000];
    ALIGNED float y[100000];

    // Initialize the arrays with random values
    for (int i = 0; i < 100000; i++) {
        x[i] = (float)rand() / RAND_MAX;
        y[i] = (float)rand() / RAND_MAX;
    }

    // Compute the dot product of the two vectors using the vectorized function
    float dot = dot_product(x, y, 100000);

    // Compute the Euclidean distance between the two vectors using the vectorized function
    float distance = euclidean_distance(x, y, 100000);

    // Compute the mean of the first vector using the vectorized function
    float mu = mean(x, 100000);

    // Compute the variance of the first vector using the vectorized function
    float var = variance(x, 100000);

    // Compute the standard deviation of the first vector using the vectorized function
    float sigma = standard_deviation(x, 100000);

    // Print the results
    printf("Dot product: %.2f\n", dot);
    printf("Euclidean distance: %.2f\n", distance);
    printf("Mean: %.2f\n", mu);
    printf("Variance: %.2f\n", var);
    printf("Standard deviation: %.2f\n", sigma);

    return 0;
}