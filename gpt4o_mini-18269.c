//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define FREQUENCY 440.0   // Frequency of the sine wave in Hz
#define DURATION 5        // Duration of the signal in seconds
#define SAMPLE_SIZE (SAMPLE_RATE * DURATION) // Total number of samples
#define PI 3.14159265358979323846

// Function declarations
void generateSineWave(double *signal, int sampleSize, double frequency, int sampleRate);
void applyLowPassFilter(double *signal, double *output, int sampleSize, double cutoffFrequency, int sampleRate);
void saveToFile(const char *filename, double *signal, int sampleSize);

// Main function
int main() {
    // Allocate memory for the signal
    double *signal = (double *)malloc(SAMPLE_SIZE * sizeof(double));
    double *filteredSignal = (double *)malloc(SAMPLE_SIZE * sizeof(double));

    if (signal == NULL || filteredSignal == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate a sine wave signal
    generateSineWave(signal, SAMPLE_SIZE, FREQUENCY, SAMPLE_RATE);

    // Apply a low-pass filter to the signal
    double cutoffFrequency = 1000.0; // Cutoff frequency in Hz
    applyLowPassFilter(signal, filteredSignal, SAMPLE_SIZE, cutoffFrequency, SAMPLE_RATE);

    // Save the original and filtered signals to files
    saveToFile("original_signal.txt", signal, SAMPLE_SIZE);
    saveToFile("filtered_signal.txt", filteredSignal, SAMPLE_SIZE);

    // Free allocated memory
    free(signal);
    free(filteredSignal);

    return 0;
}

// Function to generate a sine wave signal
void generateSineWave(double *signal, int sampleSize, double frequency, int sampleRate) {
    for (int i = 0; i < sampleSize; i++) {
        signal[i] = sin(2 * PI * frequency * i / sampleRate);
    }
}

// Function to apply a simple low-pass filter (moving average)
void applyLowPassFilter(double *signal, double *output, int sampleSize, double cutoffFrequency, int sampleRate) {
    double RC = 1.0 / (cutoffFrequency * 2 * PI);
    double dt = 1.0 / sampleRate;
    double alpha = dt / (RC + dt);

    output[0] = signal[0]; // Initialize first sample
    for (int i = 1; i < sampleSize; i++) {
        output[i] = output[i-1] + alpha * (signal[i] - output[i-1]);
    }
}

// Function to save the signal to a text file
void saveToFile(const char *filename, double *signal, int sampleSize) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }
    for (int i = 0; i < sampleSize; i++) {
        fprintf(file, "%f\n", signal[i]);
    }
    fclose(file);
}