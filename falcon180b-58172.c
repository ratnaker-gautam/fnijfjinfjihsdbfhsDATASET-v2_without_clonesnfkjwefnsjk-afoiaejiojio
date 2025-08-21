//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // Number of samples
#define Fs 1000 // Sampling frequency
#define Fc 50 // Cutoff frequency

// Function to generate a sine wave
double sine_wave(double t) {
    return sin(2 * M_PI * 50 * t);
}

// Function to apply a low-pass filter
double low_pass_filter(double x[], double y[], int n) {
    double a = 0;
    double b = 0;
    for (int i = 0; i < n; i++) {
        a += x[i];
        b += y[i];
    }
    return a / b;
}

int main() {
    // Generate a sine wave
    double t[N];
    for (int i = 0; i < N; i++) {
        t[i] = i / Fs;
    }
    double x[N];
    for (int i = 0; i < N; i++) {
        x[i] = sine_wave(t[i]);
    }

    // Apply a low-pass filter
    double y[N];
    for (int i = 0; i < N; i++) {
        y[i] = low_pass_filter(x, y, i);
    }

    // Plot the original and filtered signals
    FILE *fp;
    fp = fopen("sine_wave.txt", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f %f\n", t[i], x[i]);
    }
    fclose(fp);

    fp = fopen("filtered_sine_wave.txt", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f %f\n", t[i], y[i]);
    }
    fclose(fp);

    return 0;
}