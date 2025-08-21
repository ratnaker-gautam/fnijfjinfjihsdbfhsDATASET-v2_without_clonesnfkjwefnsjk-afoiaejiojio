//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define Fs 44100 // sampling frequency

// Function to generate a sine wave
void generate_sine_wave(float *sine_wave) {
    int i;
    for (i = 0; i < N; i++) {
        sine_wave[i] = sin(2 * M_PI * 440 * i / Fs);
    }
}

// Function to apply a low-pass filter
void low_pass_filter(float *signal, float *filtered_signal, int filter_order) {
    int i;
    float b[filter_order];
    float a[filter_order];
    float y[N];

    // Calculate filter coefficients
    for (i = 0; i < filter_order; i++) {
        b[i] = 0;
        a[i] = 1;
    }

    // Apply filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < filter_order; j++) {
            y[i] += a[j] * signal[i - j];
        }
        filtered_signal[i] = y[i];
    }
}

int main() {
    float sine_wave[N];
    float filtered_signal[N];

    // Generate sine wave
    generate_sine_wave(sine_wave);

    // Apply low-pass filter
    low_pass_filter(sine_wave, filtered_signal, 4);

    // Print results
    printf("Original signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", sine_wave[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", filtered_signal[i]);
    }
    printf("\n");

    return 0;
}