//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define DURATION 5        // Duration in seconds
#define FREQUENCY 440.0   // Frequency in Hz (A4)
#define NUM_SAMPLES (SAMPLE_RATE * DURATION)

void generate_sine_wave(double* samples, int num_samples, double frequency, double sample_rate) {
    double amplitude = 0.5; // Amplitude between 0.0 and 1.0
    for (int i = 0; i < num_samples; i++) {
        samples[i] = amplitude * sin((2 * M_PI * frequency * i) / sample_rate);
    }
}

void calculate_statistics(double* samples, int num_samples, double* mean, double* variance) {
    double sum = 0.0;
    double sum_sq = 0.0;

    for (int i = 0; i < num_samples; i++) {
        sum += samples[i];
        sum_sq += samples[i] * samples[i];
    }

    *mean = sum / num_samples;
    *variance = (sum_sq / num_samples) - (*mean * *mean);
}

void print_statistics(double mean, double variance) {
    printf("Mean of the signal: %lf\n", mean);
    printf("Variance of the signal: %lf\n", variance);
}

void write_samples_to_file(const char* filename, double* samples, int num_samples) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fwrite(samples, sizeof(double), num_samples, file);
    fclose(file);
}

int main() {
    double* samples = (double*)malloc(NUM_SAMPLES * sizeof(double));
    if (samples == NULL) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    // Generate sine wave samples
    generate_sine_wave(samples, NUM_SAMPLES, FREQUENCY, SAMPLE_RATE);

    // Calculate statistics
    double mean, variance;
    calculate_statistics(samples, NUM_SAMPLES, &mean, &variance);

    // Print statistics
    print_statistics(mean, variance);

    // Write samples to file
    const char* filename = "sine_wave_samples.dat";
    write_samples_to_file(filename, samples, NUM_SAMPLES);
    
    printf("Sine wave samples written to %s\n", filename);

    // Clean up
    free(samples);
    return 0;
}