//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int i, nfft, n, k, j, m;
    double x[100], y[100], freq, max_val, sum = 0;
    double window[100] = {0};

    // Initialize the input signal
    for (i = 0; i < 100; i++) {
        x[i] = sin(2 * PI * i / 10);
    }

    // Apply window function
    for (i = 0; i < 100; i++) {
        window[i] = 0.5 - 0.5 * cos(2 * PI * i / 99);
    }

    for (i = 0; i < 100; i++) {
        x[i] *= window[i];
    }

    // FFT
    nfft = 100;
    n = nfft / 2;
    for (i = 0; i < nfft; i++) {
        sum = 0;
        for (j = 0; j < nfft; j++) {
            k = i * j % nfft;
            sum += x[k] * cos(2 * PI * k * i / nfft);
        }
        y[i] = sum;
    }

    // Power Spectrum
    for (i = 0; i < nfft / 2; i++) {
        freq = i * (nfft / 2) / nfft;
        max_val = y[i];
        for (j = i + 1; j < nfft / 2; j++) {
            if (y[j] > max_val) {
                max_val = y[j];
            }
        }
        y[i] = max_val / (nfft / 2);
    }

    // Inverse FFT
    for (i = 0; i < nfft; i++) {
        y[i] /= nfft;
        for (j = 0; j < nfft; j++) {
            k = i * j % nfft;
            x[k] += y[j] * cos(2 * PI * k * i / nfft);
        }
    }

    // Output the result
    for (i = 0; i < 100; i++) {
        printf("%.2f\n", x[i]);
    }

    return 0;
}