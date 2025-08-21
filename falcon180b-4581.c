//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846

// Function prototypes
void fft(double *x, int n, int dir);
void bitrev(int n, int *ip);

int main() {

    double x[N];
    int i, n;

    // Generate a random signal
    for (i = 0; i < N; i++) {
        x[i] = rand() % 1000 / 1000.0;
    }

    // Perform FFT
    fft(x, N, -1);

    // Display the frequency spectrum
    for (i = 0; i < N/2; i++) {
        printf("%d %d %.2f\n", i, i, cabs(x[i])/N);
    }

    return 0;
}

// Function to perform FFT
void fft(double *x, int n, int dir) {
    int ip[n];
    int i, j, k, l;
    double w, t;

    // Bit-reversal permutation
    bitrev(n, ip);

    // FFT computation
    for (l = 1; l < n; l *= 2) {
        for (i = 0; i < n; i += 2*l) {
            for (j = 0; j < l; j++) {
                w = cexp(-2*PI*j*i/n);
                t = x[i+j] + x[i+j+l]*w;
                x[i+j] = x[i+j] - x[i+j+l]*w;
                x[i+j+l] = t;
            }
        }
    }

    // Inverse FFT
    if (dir == -1) {
        for (i = 0; i < n; i++) {
            x[i] /= n;
        }
    }
}

// Function to perform bit-reversal permutation
void bitrev(int n, int *ip) {
    int i, j, k;

    for (i = 0; i < n; i++) {
        ip[i] = i;
    }

    for (i = 1; i < n; i *= 2) {
        for (j = i; j < n; j += 2*i) {
            k = ip[j];
            ip[j] = ip[j/i];
            ip[j/i] = k;
        }
    }
}