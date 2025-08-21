//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 1024    // Sampling rate
#define FFT_SIZE 256        // Number of FFT points
#define PI 3.14159265358979323846

// Function prototypes
void generateSineWave(double* signal, double frequency, int samples);
void fft(double* real, double* imag, int n);
void printFrequencies(double* real, double* imag, int n);

int main() {
    // A mysterious array to hold our signal
    double signal[SAMPLE_RATE] = {0};
    double real[FFT_SIZE] = {0};
    double imag[FFT_SIZE] = {0};

    // Generate a sine wave at frequency 5 Hz
    generateSineWave(signal, 5.0, SAMPLE_RATE);

    // Copy the first FFT_SIZE samples of the signal into real array
    for (int i = 0; i < FFT_SIZE; i++) {
        real[i] = signal[i];
    }

    // Apply FFT
    fft(real, imag, FFT_SIZE);

    // Reveal the frequencies present
    printFrequencies(real, imag, FFT_SIZE);

    return 0;
}

// Generate a sine wave signal
void generateSineWave(double* signal, double frequency, int samples) {
    for (int i = 0; i < samples; i++) {
        signal[i] = sin(2.0 * PI * frequency * (i / (double)SAMPLE_RATE));
    }
}

// Fast Fourier Transform Implementation (Cooley-Tukey Algorithm)
void fft(double* real, double* imag, int n) {
    // Bit-reverse copy
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i < j) {
            // Swap
            double temp_real = real[i];
            double temp_imag = imag[i];
            real[i] = real[j];
            imag[i] = imag[j];
            real[j] = temp_real;
            imag[j] = temp_imag;
        }
        int m = n >> 1;
        while (m >= 1 && j >= m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }

    // FFT computation
    for (int blockSize = 2; blockSize <= n; blockSize *= 2) {
        double theta = -2.0 * PI / blockSize;
        double wTemp = sin(0.5 * theta);
        double wReal = 1.0;
        double wImag = -2.0 * wTemp * wTemp;

        for (int start = 0; start < n; start += blockSize) {
            double wr = 1.0;
            double wi = 0.0;
            for (int j = 0; j < blockSize / 2; j++) {
                int evenIndex = start + j;
                int oddIndex = start + j + blockSize / 2;
                double tempReal = wr * real[oddIndex] - wi * imag[oddIndex];
                double tempImag = wr * imag[oddIndex] + wi * real[oddIndex];
                real[oddIndex] = real[evenIndex] - tempReal;
                imag[oddIndex] = imag[evenIndex] - tempImag;
                real[evenIndex] += tempReal;
                imag[evenIndex] += tempImag;

                double tempWr = wr;
                wr = tempWr * wReal - wi * wImag;
                wi = tempWr * wImag + wi * wReal;
            }
        }
    }
}

// Print the frequencies present in the signal
void printFrequencies(double* real, double* imag, int n) {
    printf("Frequencies present:\n");
    for (int i = 0; i < n / 2; i++) {
        double magnitude = sqrt(real[i] * real[i] + imag[i] * imag[i]);
        // We only care about the magnitude greater than a threshold
        if (magnitude > 1e-6) {
            printf("Frequency bin %d: Magnitude = %lf\n", i, magnitude);
        }
    }
}