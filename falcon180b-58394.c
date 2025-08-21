//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sample rate and length
#define SAMPLE_RATE 44100
#define SAMPLE_LENGTH 44100

// Define the waveform type
#define SINE_WAVE 1
#define SQUARE_WAVE 2
#define SAWTOOTH_WAVE 3
#define TRIANGLE_WAVE 4

// Define the waveform parameters
double frequency = 440;
int waveform_type = SINE_WAVE;
double amplitude = 1.0;

// Define the function prototypes
double sine_wave(double t);
double square_wave(double t);
double sawtooth_wave(double t);
double triangle_wave(double t);

// Define the main function
int main() {
    // Initialize the sample array
    double sample_array[SAMPLE_LENGTH];

    // Generate the waveform
    for (int i = 0; i < SAMPLE_LENGTH; i++) {
        switch (waveform_type) {
            case SINE_WAVE:
                sample_array[i] = sine_wave(i / SAMPLE_RATE);
                break;
            case SQUARE_WAVE:
                sample_array[i] = square_wave(i / SAMPLE_RATE);
                break;
            case SAWTOOTH_WAVE:
                sample_array[i] = sawtooth_wave(i / SAMPLE_RATE);
                break;
            case TRIANGLE_WAVE:
                sample_array[i] = triangle_wave(i / SAMPLE_RATE);
                break;
        }
    }

    // Write the output file
    FILE *output_file = fopen("output.raw", "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }
    for (int i = 0; i < SAMPLE_LENGTH; i++) {
        fwrite(&sample_array[i], sizeof(double), 1, output_file);
    }
    fclose(output_file);

    printf("Waveform generated successfully.\n");
    return 0;
}

// Define the sine wave function
double sine_wave(double t) {
    return amplitude * sin(2 * M_PI * frequency * t);
}

// Define the square wave function
double square_wave(double t) {
    if (t < 0.5) {
        return amplitude;
    } else {
        return -amplitude;
    }
}

// Define the sawtooth wave function
double sawtooth_wave(double t) {
    return amplitude * (2 * t - 1);
}

// Define the triangle wave function
double triangle_wave(double t) {
    if (t < 0.5) {
        return amplitude * t;
    } else {
        return amplitude * (1 - t);
    }
}