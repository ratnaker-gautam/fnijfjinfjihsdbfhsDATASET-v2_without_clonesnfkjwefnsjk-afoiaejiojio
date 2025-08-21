//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265358979323846

int main() {

    // Create a complex array for input signal
    double complex input[N];

    // Create a complex array for output signal
    double complex output[N];

    // Create a real array for filter coefficients
    double filter_coeffs[10] = { 1.0, 2.0, 3.0, 2.0, 1.0 };

    // Create a real array for filter states
    double filter_states[10];

    // Initialize filter states to zero
    for (int i = 0; i < 10; i++) {
        filter_states[i] = 0.0;
    }

    // Initialize input signal with a sine wave
    for (int i = 0; i < N; i++) {
        input[i] = 0.1 * sin(2 * PI * 440 * i / Fs);
    }

    // Initialize filter states with zeros
    for (int i = 0; i < 10; i++) {
        filter_states[i] = 0.0;
    }

    // Apply filter to input signal
    for (int i = 0; i < N; i++) {
        output[i] = input[i] + 0.1 * filter_coeffs[0] * filter_states[0];
        for (int j = 1; j < 10; j++) {
            output[i] += 0.1 * filter_coeffs[j] * filter_states[j];
        }
        filter_states[0] = output[i];
        for (int j = 1; j < 10; j++) {
            filter_states[j] = filter_states[j-1];
        }
    }

    // Print input and output signals
    for (int i = 0; i < N; i++) {
        printf("Input signal at sample %d: %.2f\n", i, creal(input[i]));
        printf("Output signal at sample %d: %.2f\n", i, creal(output[i]));
    }

    return 0;
}