//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to generate a sine wave
double sine_wave(double frequency, double amplitude, double time) {
    return amplitude * sin(2 * PI * frequency * time);
}

// Function to generate a square wave
double square_wave(double frequency, double amplitude, double time) {
    return amplitude * (time - (int)time);
}

// Function to generate a triangle wave
double triangle_wave(double frequency, double amplitude, double time) {
    return amplitude * (fabs(time - (int)time) - 0.5);
}

// Function to generate a sawtooth wave
double sawtooth_wave(double frequency, double amplitude, double time) {
    return amplitude * (time - (int)time) / 2;
}

int main() {
    // Define the sampling rate
    double sampling_rate = 1000;

    // Define the duration of the signal
    double duration = 1;

    // Define the number of samples
    int num_samples = (int)(sampling_rate * duration);

    // Create an array to store the samples
    double samples[num_samples];

    // Generate a sine wave
    for (int i = 0; i < num_samples; i++) {
        samples[i] = sine_wave(100, 1, i / sampling_rate);
    }

    // Generate a square wave
    for (int i = 0; i < num_samples; i++) {
        samples[i] += square_wave(200, 1, i / sampling_rate);
    }

    // Generate a triangle wave
    for (int i = 0; i < num_samples; i++) {
        samples[i] += triangle_wave(300, 1, i / sampling_rate);
    }

    // Generate a sawtooth wave
    for (int i = 0; i < num_samples; i++) {
        samples[i] += sawtooth_wave(400, 1, i / sampling_rate);
    }

    // Write the samples to a file
    FILE *file = fopen("output.txt", "w");
    for (int i = 0; i < num_samples; i++) {
        fprintf(file, "%f\n", samples[i]);
    }
    fclose(file);

    return 0;
}