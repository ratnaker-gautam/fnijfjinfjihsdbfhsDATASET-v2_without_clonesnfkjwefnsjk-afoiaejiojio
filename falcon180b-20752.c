//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define M 10 // number of filters
#define FILTER_WIDTH 10 // width of each filter
#define FILTER_SPACING (N - M * FILTER_WIDTH) / (M - 1) // spacing between filters
#define FILTER_CENTER (FILTER_SPACING / 2) // center of each filter
#define FILTER_THRESHOLD 0.1 // threshold for filter output

int main() {
    double x[N]; // input signal
    double y[N]; // output signal
    double filter_output[M]; // output of each filter
    double filter_coeffs[M][FILTER_WIDTH]; // filter coefficients

    // Generate random input signal
    for (int i = 0; i < N; i++) {
        x[i] = rand() % 1000; // random value between 0 and 999
    }

    // Initialize filter coefficients
    for (int m = 0; m < M; m++) {
        for (int n = 0; n < FILTER_WIDTH; n++) {
            filter_coeffs[m][n] = rand() % 2 - 1; // random value between -1 and 1
        }
    }

    // Apply filters
    for (int m = 0; m < M; m++) {
        for (int n = 0; n < N; n++) {
            double sum = 0;
            for (int k = -FILTER_WIDTH / 2; k <= FILTER_WIDTH / 2; k++) {
                sum += filter_coeffs[m][k] * x[(n - FILTER_CENTER - k) % N]; // apply filter
            }
            filter_output[m] += sum; // accumulate filter output
        }
    }

    // Apply thresholding
    for (int m = 0; m < M; m++) {
        for (int n = 0; n < N; n++) {
            if (filter_output[m] > FILTER_THRESHOLD) {
                y[n] = 1;
            } else {
                y[n] = 0;
            }
        }
    }

    // Print results
    for (int n = 0; n < N; n++) {
        printf("%d ", y[n]);
    }

    return 0;
}