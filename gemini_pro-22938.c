//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to generate a sine wave
float sine_wave(float frequency, float sampling_rate, float time) {
    return sin(2 * PI * frequency * time / sampling_rate);
}

// Function to generate a square wave
float square_wave(float frequency, float sampling_rate, float time) {
    return (time - floor(time)) < (1.0 / (2 * frequency)) ? 1.0 : -1.0;
}

// Function to generate a sawtooth wave
float sawtooth_wave(float frequency, float sampling_rate, float time) {
    return (time - floor(time)) * (2 * frequency / sampling_rate);
}

// Function to generate a triangle wave
float triangle_wave(float frequency, float sampling_rate, float time) {
    float period = 1.0 / frequency;
    float half_period = period / 2.0;
    float time_in_period = fmod(time, period);
    if (time_in_period < half_period) {
        return time_in_period * (2.0 / period);
    } else {
        return (period - time_in_period) * (2.0 / period);
    }
}

int main() {
    // Define the sampling rate
    float sampling_rate = 44100.0;

    // Define the duration of the signal
    float duration = 1.0;

    // Define the number of samples
    int num_samples = (int)(sampling_rate * duration);

    // Create an array to store the samples
    float samples[num_samples];

    // Generate a sine wave
    for (int i = 0; i < num_samples; i++) {
        float time = i / sampling_rate;
        samples[i] = sine_wave(440.0, sampling_rate, time);
    }

    // Generate a square wave
    for (int i = 0; i < num_samples; i++) {
        float time = i / sampling_rate;
        samples[i] += square_wave(440.0, sampling_rate, time);
    }

    // Generate a sawtooth wave
    for (int i = 0; i < num_samples; i++) {
        float time = i / sampling_rate;
        samples[i] += sawtooth_wave(440.0, sampling_rate, time);
    }

    // Generate a triangle wave
    for (int i = 0; i < num_samples; i++) {
        float time = i / sampling_rate;
        samples[i] += triangle_wave(440.0, sampling_rate, time);
    }

    // Write the samples to a file
    FILE *fp = fopen("output.wav", "wb");
    fwrite(samples, sizeof(float), num_samples, fp);
    fclose(fp);

    return 0;
}