//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the signal to be processed
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100
float signal[NUM_SAMPLES];

// Initialize the signal with a sine wave
void init_signal() {
    int i;
    for (i = 0; i < NUM_SAMPLES; i++) {
        signal[i] = sin(2 * M_PI * i / SAMPLE_RATE);
    }
}

// Apply a low-pass filter to the signal
void low_pass_filter(float cutoff_frequency) {
    int i;
    float b0, b1, b2, a0, a1, a2;
    float xn1, xn2, yn1, yn2;

    // Calculate filter coefficients
    b0 = 1;
    b1 = -2 * cutoff_frequency / SAMPLE_RATE;
    b2 = 1;
    a0 = 1 + b0;
    a1 = -2 * cutoff_frequency / SAMPLE_RATE;
    a2 = 1 - b0;

    // Apply filter to signal
    for (i = 0; i < NUM_SAMPLES; i++) {
        xn1 = signal[i] + b1 * signal[i - 1] + b2 * signal[i - 2];
        xn2 = signal[i] + a1 * xn1 + a2 * xn1;
        yn1 = b0 * signal[i] + b1 * xn1 + b2 * xn2 - a1 * yn1 - a2 * yn2;
        yn2 = yn1;
        signal[i] = yn1;
    }
}

int main() {
    init_signal();
    low_pass_filter(1000);

    // Print the filtered signal
    int i;
    for (i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", signal[i]);
    }

    return 0;
}