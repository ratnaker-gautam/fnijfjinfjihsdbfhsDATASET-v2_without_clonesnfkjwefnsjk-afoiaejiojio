//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0   // Frequency in Hertz (A4)
#define DURATION 5        // Duration in seconds
#define BUFFER_SIZE 2048  // Number of samples per buffer

typedef struct {
    double *real;
    double *imag;
    int size;
} ComplexSignal;

// Function to generate a sine wave
void generateSineWave(double frequency, int sample_rate, double duration, double *buffer, int bufferSize) {
    for (int i = 0; i < bufferSize; i++) {
        buffer[i] = sin(2 * M_PI * frequency * (i / (double)sample_rate));
    }
}

// Function to apply a Fast Fourier Transform (FFT)
void fft(complex double *x, int N) {
    if (N <= 1) return;

    complex double even[N/2], odd[N/2];
    for (int k = 0; k < N/2; k++) {
        even[k] = x[k*2];
        odd[k] = x[k*2 + 1];
    }

    fft(even, N/2);
    fft(odd, N/2);

    for (int k = 0; k < N/2; k++) {
        complex double t = cexp(-2.0 * I * M_PI * k / N) * odd[k];
        x[k] = even[k] + t;
        x[k + N/2] = even[k] - t;
    }
}

// Function to create a complex signal for FFT
ComplexSignal createComplexSignal(double *buffer, int bufferSize) {
    ComplexSignal signal;
    signal.size = bufferSize;
    signal.real = (double *)malloc(bufferSize * sizeof(double));
    signal.imag = (double *)malloc(bufferSize * sizeof(double));
    
    for (int i = 0; i < bufferSize; i++) {
        signal.real[i] = buffer[i];
        signal.imag[i] = 0.0; // Imaginary part is zero for time-domain signals
    }
    
    return signal;
}

// Function to free complex signal memory
void freeComplexSignal(ComplexSignal *signal) {
    free(signal->real);
    free(signal->imag);
}

// Function to output the FFT result
void outputFFTResult(complex double *x, int N) {
    printf("FFT Result:\n");
    for (int i = 0; i < N; i++) {
        printf("%d: %.2f + %.2fi\n", i, creal(x[i]), cimag(x[i]));
    }
}

int main() {
    // Step 1: Generate Sine Wave
    int bufferSize = SAMPLE_RATE * DURATION;
    double *sineWaveBuffer = (double *)malloc(bufferSize * sizeof(double));
    
    generateSineWave(FREQUENCY, SAMPLE_RATE, DURATION, sineWaveBuffer, bufferSize);

    // Step 2: Prepare for FFT
    complex double *fftBuffer = (complex double *)malloc(bufferSize * sizeof(complex double));
    for (int i = 0; i < bufferSize; i++) {
        fftBuffer[i] = sineWaveBuffer[i];
    }

    // Step 3: Perform FFT
    fft(fftBuffer, bufferSize);
    
    // Step 4: Output FFT Results
    outputFFTResult(fftBuffer, bufferSize);

    // Free memory
    free(sineWaveBuffer);
    free(fftBuffer);
    return 0;
}