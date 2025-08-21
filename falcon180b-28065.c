//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BLOCK_SIZE 1024

// Signal generator
void generate_signal(float *signal, int length) {
    for (int i = 0; i < length; i++) {
        signal[i] = sin(2 * M_PI * 440 * i / SAMPLE_RATE);
    }
}

// Windowing function
void apply_window(float *signal, int length, float *window) {
    for (int i = 0; i < length; i++) {
        signal[i] *= window[i];
    }
}

// FFT implementation
void fft(float *signal, int length) {
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < length; j++) {
            float angle = 2 * M_PI * j * i / length;
            signal[j] += signal[i] * cos(angle) - signal[i + 1] * sin(angle);
        }
    }
}

// Main function
int main() {
    // Generate signal
    float signal[BLOCK_SIZE];
    generate_signal(signal, BLOCK_SIZE);

    // Apply window
    float window[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) {
        window[i] = 0.5 - 0.5 * cos(2 * M_PI * i / BLOCK_SIZE);
    }
    apply_window(signal, BLOCK_SIZE, window);

    // FFT
    fft(signal, BLOCK_SIZE);

    // Print result
    for (int i = 0; i < BLOCK_SIZE / 2; i++) {
        printf("%f\n", signal[i]);
    }

    return 0;
}