//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Length of signal
#define FS 44100 // Sampling frequency

// Function prototypes
void generate_signal(double* signal);
void apply_lowpass_filter(double* signal, double* filtered_signal);

int main() {
    double signal[N];
    double filtered_signal[N];

    // Generate a 5 Hz sine wave
    generate_signal(signal);

    // Apply a lowpass filter with a cutoff frequency of 100 Hz
    apply_lowpass_filter(signal, filtered_signal);

    // Print the original and filtered signals
    printf("Original signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", filtered_signal[i]);
    }
    printf("\n");

    return 0;
}

// Function to generate a 5 Hz sine wave
void generate_signal(double* signal) {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * M_PI * 5 * i / FS);
    }
}

// Function to apply a lowpass filter with a cutoff frequency of 100 Hz
void apply_lowpass_filter(double* signal, double* filtered_signal) {
    double b[5] = {0.0001, 0.0004, 0.0012, 0.0048, 0.0192};
    double a[5] = {1, -0.9999, 0.9999, -0.9999, 0.0001};
    int n = 5;

    // Apply the filter using the convolution method
    for (int i = 0; i < N; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++) {
            sum += b[j] * signal[i - j];
        }
        filtered_signal[i] = sum;
    }
}