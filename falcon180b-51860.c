//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generate_sine_wave(double frequency, int duration, FILE *output_file) {
    int i;
    double sample_duration = 1.0 / SAMPLE_RATE;
    double amplitude = 0.5; // Adjust this value to change the volume of the sine wave
    double phase = 0.0;

    for (i = 0; i < duration * SAMPLE_RATE; i++) {
        double time = i * sample_duration;
        double sample = amplitude * sin(2 * PI * frequency * time + phase);
        fprintf(output_file, "%f\n", sample);
    }
}

// Function to apply a low-pass filter to the audio data
void low_pass_filter(double cutoff_frequency, int duration, FILE *input_file, FILE *output_file) {
    int i;
    double sample_duration = 1.0 / SAMPLE_RATE;
    double a = 2.0 * cutoff_frequency * M_PI / SAMPLE_RATE;
    double b = 1.0 - cos(a);
    double x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0;

    for (i = 0; i < duration * SAMPLE_RATE; i++) {
        double input_sample = fscanf(input_file, "%f", &input_sample);
        double output_sample = b * input_sample + (1.0 - b) * y1;
        y2 = y1;
        y1 = output_sample;
        fprintf(output_file, "%f\n", output_sample);
    }
}

int main() {
    FILE *input_file, *output_file;

    // Open input and output files
    input_file = fopen("input.txt", "r");
    output_file = fopen("output.txt", "w");

    // Generate a 440 Hz sine wave for 5 seconds
    generate_sine_wave(440, 5, output_file);

    // Apply a low-pass filter with a cutoff frequency of 1000 Hz
    low_pass_filter(1000, 5, input_file, output_file);

    // Close input and output files
    fclose(input_file);
    fclose(output_file);

    return 0;
}