//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: active
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.141592653589793

int main() {
    // Define signal parameters
    double fs = 44100.0; // sampling frequency
    double w0 = 440.0; // fundamental frequency of a sine wave
    double t = 0.0; // time variable
    int n = 44100; // number of samples
    
    // Define sine wave coefficients
    double a[n];
    for (int i = 0; i < n; i++) {
        a[i] = cos(w0 * 2 * PI * i / fs);
    }
    
    // Calculate window function coefficients
    double w[n];
    for (int i = 0; i < n; i++) {
        w[i] = 0.5 * (1 - cos(2 * PI * i / n));
    }
    
    // Apply window function to sine wave coefficients
    for (int i = 0; i < n; i++) {
        a[i] *= w[i];
    }
    
    // Calculate Fourier transform of windowed sine wave
    double fft[n];
    for (int i = 0; i < n; i++) {
        fft[i] = 0.0;
        for (int j = 0; j < n; j++) {
            fft[i] += a[j] * cos(2 * PI * i * j / n);
        }
    }
    
    // Calculate inverse Fourier transform of FFT coefficients
    double ifft[n];
    for (int i = 0; i < n; i++) {
        ifft[i] = 0.0;
        for (int j = 0; j < n; j++) {
            ifft[i] += fft[j] * cos(2 * PI * i * j / n);
        }
    }
    
    // Print FFT coefficients
    for (int i = 0; i < n; i++) {
        printf("%f ", fft[i]);
    }
    
    // Print inverse FFT coefficients
    for (int i = 0; i < n; i++) {
        printf("%f ", ifft[i]);
    }
    
    return 0;
}