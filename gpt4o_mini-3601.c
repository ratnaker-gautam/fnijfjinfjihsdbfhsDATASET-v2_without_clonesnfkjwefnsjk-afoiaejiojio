//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 48000
#define DURATION 2 // Duration in seconds
#define FREQUENCY 440 // Frequency in hertz

// Function to generate a sine wave
void generateSineWave(double *buffer, int length, double frequency, double sampleRate) {
    for (int i = 0; i < length; i++) {
        buffer[i] = sin(2 * PI * frequency * (i / sampleRate));
    }
}

// Function to perform Discrete Fourier Transform
void DFT(double *inReal, double *inImag, double *outReal, double *outImag, int N) {
    for (int k = 0; k < N; k++) {
        outReal[k] = outImag[k] = 0.0;
        for (int n = 0; n < N; n++) {
            double angle = 2 * PI * n * k / N;
            outReal[k] += inReal[n] * cos(angle) + inImag[n] * sin(angle);
            outImag[k] += -inReal[n] * sin(angle) + inImag[n] * cos(angle);
        }
    }
}

// Function to normalize the DFT output
void normalizeDFT(double *real, double *imag, int N) {
    for (int i = 0; i < N; i++) {
        real[i] /= N;
        imag[i] /= N;
    }
}

// Main program
int main() {
    // Total number of samples
    int totalSamples = SAMPLE_RATE * DURATION;

    // Allocate memory for input and output arrays
    double *sineWave = (double *)malloc(totalSamples * sizeof(double));
    double *dftReal = (double *)malloc(totalSamples * sizeof(double));
    double *dftImag = (double *)malloc(totalSamples * sizeof(double));
    double *normalizedReal = (double *)malloc(totalSamples * sizeof(double));
    double *normalizedImag = (double *)malloc(totalSamples * sizeof(double));

    // Check for memory allocation success
    if (!sineWave || !dftReal || !dftImag || !normalizedReal || !normalizedImag) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate the sine wave
    printf("Generating a sine wave of frequency %.1f Hz\n", FREQUENCY);
    generateSineWave(sineWave, totalSamples, FREQUENCY, SAMPLE_RATE);

    // Perform Discrete Fourier Transform
    printf("Calculating DFT...\n");
    DFT(sineWave, NULL, dftReal, dftImag, totalSamples);

    // Normalize the DFT output
    normalizeDFT(dftReal, dftImag, totalSamples);

    // Output results
    FILE *outputFile = fopen("dft_output.txt", "w");
    if (!outputFile) {
        fprintf(stderr, "Error opening output file\n");
        free(sineWave);
        free(dftReal);
        free(dftImag);
        free(normalizedReal);
        free(normalizedImag);
        return 1;
    }

    fprintf(outputFile, "Frequency (Hz)\tMagnitude\n");
    for (int i = 0; i < totalSamples; i++) {
        double magnitude = sqrt(dftReal[i] * dftReal[i] + dftImag[i] * dftImag[i]);
        fprintf(outputFile, "%d\t%.5f\n", i, magnitude);
    }

    // Close the file
    fclose(outputFile);

    // Clean up memory
    free(sineWave);
    free(dftReal);
    free(dftImag);
    free(normalizedReal);
    free(normalizedImag);

    printf("DFT output has been written to dft_output.txt\n");
    return 0;
}