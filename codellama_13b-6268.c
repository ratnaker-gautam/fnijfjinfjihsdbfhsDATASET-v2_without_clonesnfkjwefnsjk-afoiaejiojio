//Code Llama-13B DATASET v1.0 Category: Audio processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440
#define SAMPLES 4096

// Function to generate a sine wave
float generate_sine(float frequency, float amplitude, float phase) {
    return amplitude * sin(2 * M_PI * frequency * phase / SAMPLE_RATE);
}

// Function to generate a square wave
float generate_square(float frequency, float amplitude, float phase) {
    return amplitude * (sin(2 * M_PI * frequency * phase / SAMPLE_RATE) > 0 ? 1 : -1);
}

// Function to generate a sawtooth wave
float generate_sawtooth(float frequency, float amplitude, float phase) {
    return amplitude * (2 * (phase / SAMPLE_RATE) - 1);
}

// Function to generate a triangle wave
float generate_triangle(float frequency, float amplitude, float phase) {
    return amplitude * (4 * (phase / SAMPLE_RATE) - 1) - (phase / SAMPLE_RATE) / 2;
}

// Function to generate a noise wave
float generate_noise(float frequency, float amplitude, float phase) {
    return amplitude * (float)rand() / (float)RAND_MAX;
}

int main() {
    // Initialize variables
    float sample_rate = SAMPLE_RATE;
    float frequency = FREQUENCY;
    float amplitude = 1.0;
    float phase = 0.0;
    float sample;

    // Generate a sine wave
    sample = generate_sine(frequency, amplitude, phase);
    printf("Sine wave: %f\n", sample);

    // Generate a square wave
    sample = generate_square(frequency, amplitude, phase);
    printf("Square wave: %f\n", sample);

    // Generate a sawtooth wave
    sample = generate_sawtooth(frequency, amplitude, phase);
    printf("Sawtooth wave: %f\n", sample);

    // Generate a triangle wave
    sample = generate_triangle(frequency, amplitude, phase);
    printf("Triangle wave: %f\n", sample);

    // Generate a noise wave
    sample = generate_noise(frequency, amplitude, phase);
    printf("Noise wave: %f\n", sample);

    return 0;
}