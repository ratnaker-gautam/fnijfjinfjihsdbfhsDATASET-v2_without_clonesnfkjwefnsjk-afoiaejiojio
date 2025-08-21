//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define WINDOW_SIZE 1024

int main() {
    int i, j;
    double x[WINDOW_SIZE];
    double y[WINDOW_SIZE];
    double window[WINDOW_SIZE];

    // Generate a windowed sine wave
    for (i = 0; i < WINDOW_SIZE; i++) {
        x[i] = sin(2 * M_PI * i / (WINDOW_SIZE / 2));
    }

    // Apply a window function
    for (i = 0; i < WINDOW_SIZE; i++) {
        window[i] = 0.5 - 0.5 * cos(2 * M_PI * i / (WINDOW_SIZE / 2));
    }

    for (i = 0; i < WINDOW_SIZE; i++) {
        x[i] *= window[i];
    }

    // Perform Fourier transform
    fft(x, WINDOW_SIZE);

    // Print results
    printf("Original signal:\n");
    for (i = 0; i < WINDOW_SIZE; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Frequency domain representation:\n");
    for (i = 0; i < WINDOW_SIZE / 2; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    return 0;
}

// Perform Fourier transform
void fft(double x[], int N) {
    int i, j, k, m;
    double w, wr, wi, tr, ti;
    double even[N], odd[N];

    for (i = 0; i < N; i++) {
        even[i] = x[i];
        odd[i] = 0;
    }

    for (m = 1; m < N; m *= 2) {
        for (i = 0; i < N; i += 2 * m) {
            for (j = 0; j < m; j++) {
                k = i + j;
                tr = even[k];
                ti = odd[k];
                wr = cos(2 * M_PI / m * j);
                wi = sin(2 * M_PI / m * j);
                even[k] = tr + wr * even[k + m] - ti * wi * odd[k + m];
                odd[k] = ti + wr * odd[k + m] + tr * wi * even[k + m];
            }
        }
    }
}