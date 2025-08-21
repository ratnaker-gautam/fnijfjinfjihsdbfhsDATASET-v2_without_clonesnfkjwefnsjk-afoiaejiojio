//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define N 1024
#define PI 3.14159265358979323846
#define FS 44100
#define T 1.0/FS

// Generate a sine wave
void generate_sine_wave(double *wave, double freq, int n) {
    int i;
    double t;
    for(i=0; i<n; i++) {
        t = i*T;
        wave[i] = sin(2*PI*freq*t);
    }
}

// Apply a low-pass filter
void low_pass_filter(double *wave, double *filtered_wave, int n) {
    int i;
    double alpha = 0.99;
    double y_n_1 = 0.0;
    filtered_wave[0] = wave[0];
    for(i=1; i<n; i++) {
        y_n_1 = alpha*y_n_1 + (1-alpha)*wave[i];
        filtered_wave[i] = y_n_1;
    }
}

int main() {
    double sine_wave[N];
    double filtered_wave[N];
    int i;

    // Generate a sine wave
    generate_sine_wave(sine_wave, 440, N);

    // Apply a low-pass filter
    low_pass_filter(sine_wave, filtered_wave, N);

    // Print the original and filtered waveforms
    printf("Original waveform:\n");
    for(i=0; i<N; i++) {
        printf("%f ", sine_wave[i]);
    }
    printf("\n");

    printf("Filtered waveform:\n");
    for(i=0; i<N; i++) {
        printf("%f ", filtered_wave[i]);
    }
    printf("\n");

    return 0;
}