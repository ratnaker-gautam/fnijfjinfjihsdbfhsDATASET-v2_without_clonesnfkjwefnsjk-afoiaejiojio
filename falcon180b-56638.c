//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define M 1024
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(float* wave, int length) {
    int i;
    for (i = 0; i < length; i++) {
        wave[i] = sin(2 * PI * i / length);
    }
}

// Function to apply a low-pass filter
void low_pass_filter(float* input, float* output, int length) {
    int i;
    float b = 0.5;
    float a = 1 - b;

    for (i = 0; i < length; i++) {
        output[i] = a * input[i] + b * output[i - 1];
    }
}

// Function to apply a high-pass filter
void high_pass_filter(float* input, float* output, int length) {
    int i;
    float b = 0.5;
    float a = 1 - b;

    for (i = 0; i < length; i++) {
        output[i] = a * input[i] - b * output[i - 1];
    }
}

int main() {
    float sine_wave[N];
    float low_pass_output[N];
    float high_pass_output[N];

    // Generate a sine wave
    generate_sine_wave(sine_wave, N);

    // Apply a low-pass filter
    low_pass_filter(sine_wave, low_pass_output, N);

    // Apply a high-pass filter
    high_pass_filter(sine_wave, high_pass_output, N);

    // Print the results
    printf("Sine Wave:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", sine_wave[i]);
    }
    printf("\n\n");

    printf("Low-pass Filter Output:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", low_pass_output[i]);
    }
    printf("\n\n");

    printf("High-pass Filter Output:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", high_pass_output[i]);
    }
    printf("\n\n");

    return 0;
}