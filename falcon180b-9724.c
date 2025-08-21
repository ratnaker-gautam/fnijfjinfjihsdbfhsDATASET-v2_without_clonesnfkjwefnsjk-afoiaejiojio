//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000 // number of samples

// generate a sine wave with a frequency of 100 Hz and a duration of 1 second
void generate_sine_wave(double* wave, int n) {
    double t = 0.0;
    double f = 100.0; // frequency in Hz
    for (int i = 0; i < n; i++) {
        wave[i] = sin(2.0*PI*f*t);
        t += 1.0/(f*n); // time increment for each sample
    }
}

// apply a low-pass filter to the signal
void low_pass_filter(double* wave, int n, double cutoff_freq) {
    double alpha = 2.0*PI*cutoff_freq;
    double beta = 1.0 - alpha;
    double x0 = 0.0;
    double y0 = 0.0;
    double x1 = wave[0];
    double y1 = x1;
    for (int i = 1; i < n; i++) {
        double x2 = wave[i];
        double y2 = (alpha*x2 + beta*y1) / (1.0 + alpha*beta);
        wave[i] = y2;
        x1 = x2;
        y1 = y2;
    }
}

int main() {
    double wave[N];
    generate_sine_wave(wave, N);
    low_pass_filter(wave, N, 50.0); // cutoff frequency of 50 Hz
    printf("Original signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", wave[i]);
    }
    printf("\n");
    printf("Filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", wave[i]);
    }
    printf("\n");
    return 0;
}