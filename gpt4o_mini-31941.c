//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define SAMPLE_RATE 8000
#define NUM_SAMPLES 1024
#define PI 3.14159265358979323846

typedef struct {
    float real;
    float imag;
} Complex;

void generateSineWave(float *signal, int frequency, float duration);
void fft(Complex *x, int N);
void ifft(Complex *x, int N);
void printSignal(float *signal, int length);
void applyLowPassFilter(Complex *spectrum, int length, int cutoff);
void plotFrequencyDomain(Complex *spectrum, int length);

int main() {
    float signal[NUM_SAMPLES];
    Complex spectrum[NUM_SAMPLES];
    
    // Generate a sine wave of 440Hz (A4 note) for 0.128 seconds
    generateSineWave(signal, 440, 0.128);
    
    // Print the generated signal
    printf("Generated Sine Wave:\n");
    printSignal(signal, NUM_SAMPLES);
    
    // Prepare data for FFT
    for (int i = 0; i < NUM_SAMPLES; i++) {
        spectrum[i].real = signal[i];
        spectrum[i].imag = 0.0;
    }

    // Perform FFT on the signal
    fft(spectrum, NUM_SAMPLES);
    
    // Print frequency domain representation
    printf("\nFrequency Domain Representation:\n");
    plotFrequencyDomain(spectrum, NUM_SAMPLES);
    
    // Apply low-pass filter with cutoff frequency of 1000 Hz
    applyLowPassFilter(spectrum, NUM_SAMPLES, 1000);

    // Perform IFFT to retrieve time-domain signal
    ifft(spectrum, NUM_SAMPLES);
    
    // Print filtered signal
    printf("\nFiltered Signal:\n");
    printSignal(spectrum, NUM_SAMPLES);

    return 0;
}

void generateSineWave(float *signal, int frequency, float duration) {
    int samples = (int)(duration * SAMPLE_RATE);
    for (int i = 0; i < samples; i++) {
        signal[i] = 0.5 * sinf(2 * PI * frequency * ((float)i / SAMPLE_RATE));
    }
}

void fft(Complex *x, int N) {
    if (N <= 1) return;

    Complex odd[N/2];
    Complex even[N/2];

    for (int i = 0; i < N / 2; i++) {
        even[i] = x[i * 2];
        odd[i] = x[i * 2 + 1];
    }

    fft(even, N / 2);
    fft(odd, N / 2);

    for (int k = 0; k < N / 2; k++) {
        float t = -2 * PI * k / N;
        Complex e = { cos(t), sin(t) };
        Complex temp = { e.real * odd[k].real - e.imag * odd[k].imag, 
                         e.real * odd[k].imag + e.imag * odd[k].real };
        x[k].real = even[k].real + temp.real;
        x[k].imag = even[k].imag + temp.imag;
        x[k + N / 2].real = even[k].real - temp.real;
        x[k + N / 2].imag = even[k].imag - temp.imag;
    }
}

void ifft(Complex *x, int N) {
    for (int i = 0; i < N; i++) {
        x[i].imag = -x[i].imag;
    }
    fft(x, N);
    for (int i = 0; i < N; i++) {
        x[i].real /= N;
        x[i].imag = -x[i].imag / N;
    }
}

void printSignal(float *signal, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d: %.5f\n", i, signal[i]);
    }
}

void applyLowPassFilter(Complex *spectrum, int length, int cutoff) {
    int cutoffIndex = cutoff * length / (SAMPLE_RATE / 2);
    for (int i = cutoffIndex; i < length - cutoffIndex; i++) {
        spectrum[i].real = 0;
        spectrum[i].imag = 0;
    }
}

void plotFrequencyDomain(Complex *spectrum, int length) {
    for (int i = 0; i < length / 2; i++) {
        float magnitude = sqrtf(spectrum[i].real * spectrum[i].real + spectrum[i].imag * spectrum[i].imag);
        printf("Frequency %d Hz: Magnitude = %.5f\n", i * SAMPLE_RATE / length, magnitude);
    }
}