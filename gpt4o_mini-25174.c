//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

#define N 1024 // Number of samples
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generateSineWave(double *sineWave, double frequency, double sampleRate) {
    for(int n = 0; n < N; n++) {
        sineWave[n] = sin(2 * PI * frequency * n / sampleRate);
    }
}

// Function to apply a Hamming window
void applyHammingWindow(double *signal) {
    for(int n = 0; n < N; n++) {
        signal[n] *= 0.54 - 0.46 * cos((2 * PI * n) / (N - 1));
    }
}

// Function to perform the FFT
void performFFT(double *input, fftw_complex *output) {
    fftw_plan plan = fftw_plan_dft_r2c_1d(N, input, output, FFTW_ESTIMATE);
    fftw_execute(plan);
    fftw_destroy_plan(plan);
}

// Function to calculate the magnitude of the complex FFT result
void calculateMagnitude(fftw_complex *input, double *magnitude) {
    for(int n = 0; n < N; n++) {
        magnitude[n] = sqrt(creal(input[n]) * creal(input[n]) + cimag(input[n]) * cimag(input[n]));
    }
}

// Function to save the output to a file
void saveToFile(double *data, const char *filename) {
    FILE *file = fopen(filename, "w");
    if(file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    for(int n = 0; n < N; n++) {
        fprintf(file, "%f\n", data[n]);
    }
    
    fclose(file);
}

int main() {
    double *sineWave = (double *)malloc(N * sizeof(double));
    fftw_complex *fftResult = (fftw_complex *)malloc((N / 2 + 1) * sizeof(fftw_complex));
    double *magnitude = (double *)malloc((N / 2 + 1) * sizeof(double));

    double frequency = 50.0; // Frequency of the sine wave
    double sampleRate = 1000.0; // Sample rate in Hz

    // Generating sine wave
    printf("Generating Sine Wave...\n");
    generateSineWave(sineWave, frequency, sampleRate);

    // Applying Hamming window
    printf("Applying Hamming Window...\n");
    applyHammingWindow(sineWave);

    // Performing FFT
    printf("Performing FFT...\n");
    performFFT(sineWave, fftResult);

    // Calculating magnitude
    printf("Calculating Magnitude...\n");
    calculateMagnitude(fftResult, magnitude);

    // Saving results to file
    saveToFile(magnitude, "fft_magnitude.txt");

    // Cleanup
    free(sineWave);
    free(fftResult);
    free(magnitude);

    printf("Process completed. FFT magnitude saved to 'fft_magnitude.txt'.\n");
    return 0;
}