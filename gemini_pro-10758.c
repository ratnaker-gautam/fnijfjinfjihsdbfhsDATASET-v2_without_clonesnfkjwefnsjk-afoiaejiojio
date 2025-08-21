//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to generate a complex sinusoid
complex float generate_sinusoid(float frequency, float sample_rate, float duration) {
    complex float sinusoid = 0;
    float theta = 0;
    int num_samples = (int) (sample_rate * duration);

    for (int i = 0; i < num_samples; i++) {
        theta += 2 * PI * frequency / sample_rate;
        sinusoid += cexpf(I * theta);
    }

    return sinusoid;
}

// Function to perform FFT on a complex signal
void fft(complex float *signal, int num_samples) {
    if (num_samples == 1) {
        return;
    }

    complex float *even = malloc(num_samples / 2 * sizeof(complex float));
    complex float *odd = malloc(num_samples / 2 * sizeof(complex float));

    for (int i = 0; i < num_samples / 2; i++) {
        even[i] = signal[2 * i];
        odd[i] = signal[2 * i + 1];
    }

    fft(even, num_samples / 2);
    fft(odd, num_samples / 2);

    for (int i = 0; i < num_samples / 2; i++) {
        complex float twiddle_factor = cexpf(-2 * PI * I * i / num_samples);
        signal[i] = even[i] + twiddle_factor * odd[i];
        signal[i + num_samples / 2] = even[i] - twiddle_factor * odd[i];
    }

    free(even);
    free(odd);
}

// Function to perform IFFT on a complex signal
void ifft(complex float *signal, int num_samples) {
    if (num_samples == 1) {
        return;
    }

    complex float *even = malloc(num_samples / 2 * sizeof(complex float));
    complex float *odd = malloc(num_samples / 2 * sizeof(complex float));

    for (int i = 0; i < num_samples / 2; i++) {
        even[i] = signal[2 * i];
        odd[i] = signal[2 * i + 1];
    }

    ifft(even, num_samples / 2);
    ifft(odd, num_samples / 2);

    for (int i = 0; i < num_samples / 2; i++) {
        complex float twiddle_factor = cexpf(2 * PI * I * i / num_samples);
        signal[i] = even[i] + twiddle_factor * odd[i];
        signal[i + num_samples / 2] = even[i] - twiddle_factor * odd[i];
    }

    free(even);
    free(odd);
}

int main() {
    // Generate a complex sinusoid
    complex float sinusoid = generate_sinusoid(1000, 44100, 1);

    // Perform FFT on the sinusoid
    int num_samples = 4096;
    complex float *fft_result = malloc(num_samples * sizeof(complex float));
    for (int i = 0; i < num_samples; i++) {
        fft_result[i] = 0;
    }
    fft_result[0] = sinusoid;
    fft(fft_result, num_samples);

    // Perform IFFT on the FFT result
    complex float *ifft_result = malloc(num_samples * sizeof(complex float));
    ifft(fft_result, num_samples);

    // Print the original sinusoid and the IFFT result
    printf("Original sinusoid:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%f + %fi\n", creal(sinusoid), cimag(sinusoid));
    }

    printf("\nIFFT result:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%f + %fi\n", creal(ifft_result[i]), cimag(ifft_result[i]));
    }

    free(fft_result);
    free(ifft_result);

    return 0;
}