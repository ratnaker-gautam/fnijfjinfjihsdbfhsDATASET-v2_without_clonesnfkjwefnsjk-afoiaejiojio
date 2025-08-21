//Code Llama-13B DATASET v1.0 Category: Audio processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define BUFFER_SIZE 1024

// Function to generate a sine wave
void generate_sine_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = sin(2 * M_PI * i / SAMPLE_RATE);
    }
}

// Function to generate a square wave
void generate_square_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (sin(2 * M_PI * i / SAMPLE_RATE) > 0) ? 1 : -1;
    }
}

// Function to generate a sawtooth wave
void generate_sawtooth_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (i % 2) ? 1 : -1;
    }
}

// Function to generate a triangle wave
void generate_triangle_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (sin(2 * M_PI * i / SAMPLE_RATE) / (i + 1));
    }
}

// Function to generate a noise wave
void generate_noise_wave(float* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (float)rand() / RAND_MAX;
    }
}

int main() {
    float buffer[BUFFER_SIZE];
    int i;

    // Generate a sine wave
    generate_sine_wave(buffer, BUFFER_SIZE);

    // Generate a square wave
    generate_square_wave(buffer, BUFFER_SIZE);

    // Generate a sawtooth wave
    generate_sawtooth_wave(buffer, BUFFER_SIZE);

    // Generate a triangle wave
    generate_triangle_wave(buffer, BUFFER_SIZE);

    // Generate a noise wave
    generate_noise_wave(buffer, BUFFER_SIZE);

    // Print the generated waveforms
    for (i = 0; i < BUFFER_SIZE; i++) {
        printf("%f\n", buffer[i]);
    }

    return 0;
}