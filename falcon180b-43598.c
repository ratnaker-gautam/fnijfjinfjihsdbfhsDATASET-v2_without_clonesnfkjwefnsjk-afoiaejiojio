//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of samples
#define N 1000

// Define the sampling frequency
#define fs 44100

// Define the time duration of the signal
#define T 1

// Define the frequency of the signal
#define f 440

// Define the time vector
double t[N];

// Define the signal vector
double y[N];

// Define the frequency vector
double fft[N/2];

// Define the main function
int main() {
    // Initialize the time vector
    for (int i = 0; i < N; i++) {
        t[i] = (double)i/fs;
    }

    // Initialize the signal vector
    for (int i = 0; i < N; i++) {
        y[i] = sin(2*M_PI*f*t[i]);
    }

    // Perform the FFT
    for (int i = 0; i < N/2; i++) {
        double sum = 0;
        for (int j = 0; j < N; j++) {
            sum += y[j]*cos(2*M_PI*i*j/N);
        }
        fft[i] = sum;
    }

    // Calculate the frequency resolution
    double freq_res = fs/(N/2);

    // Calculate the frequency vector
    for (int i = 0; i < N/2; i++) {
        fft[i] *= freq_res;
    }

    // Print the frequency vector
    printf("Frequency Vector:\n");
    for (int i = 0; i < N/2; i++) {
        printf("%f\n", fft[i]);
    }

    return 0;
}