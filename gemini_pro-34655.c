//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// What the heck is this? A Fourier transform?
void fft(double *x, double *y, int n) {
    int i, j, k;
    double c, s, t;
    for (j = 1; j < n; j++) {
        for (i = j; i < n; i++) {
            k = n >> 1;
            while (k >= 1 && i >= k) {
                i -= k;
                k >>= 1;
            }
            if (i > j) {
                t = x[i]; x[i] = x[j]; x[j] = t;
                t = y[i]; y[i] = y[j]; y[j] = t;
            }
        }
    }
    c = -1.0;
    s = 0.0;
    for (j = 0; j < n >> 1; j++) {
        for (i = j; i < n; i += n >> 1) {
            t = c * x[i + (n >> 1)] - s * y[i + (n >> 1)];
            y[i + (n >> 1)] = c * y[i + (n >> 1)] + s * x[i + (n >> 1)];
            x[i + (n >> 1)] = t;
        }
        t = c;
        c = c * c - s * s;
        s = t * s + s * c;
    }
}

int main() {
    // Whoa, we're analyzing a signal!
    int n = 1024;
    double x[n], y[n];
    for (int i = 0; i < n; i++) {
        x[i] = sin(2 * M_PI * 440 * i / 44100);
        y[i] = 0;
    }

    // Here we go, let's transform it!
    fft(x, y, n);

    // Alright, let's see what we got
    for (int i = 0; i < n; i++) {
        printf("%f %f\n", x[i], y[i]);
    }

    return 0;
}