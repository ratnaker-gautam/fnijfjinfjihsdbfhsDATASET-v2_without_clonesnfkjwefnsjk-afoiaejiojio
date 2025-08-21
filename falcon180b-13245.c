//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the length of the signal
#define N 1000

// Define the sampling frequency
#define fs 1000

// Define the amplitude and frequency of the sine wave
#define A 0.5
#define f 50

int main() {
    // Initialize the signal
    double signal[N];
    for(int i=0; i<N; i++) {
        signal[i] = 0.0;
    }

    // Generate the sine wave
    for(int i=0; i<N; i++) {
        signal[i] += A*sin(2*M_PI*f*(double)i/fs);
    }

    // Add noise to the signal
    for(int i=0; i<N; i++) {
        signal[i] += rand()/RAND_MAX;
    }

    // Apply a low-pass filter to the signal
    double filter_coefficients[5] = {1.0, -1.0, 1.0, -1.0, 0.0};
    double filtered_signal[N];
    for(int i=0; i<N; i++) {
        double sum = 0.0;
        for(int j=0; j<5; j++) {
            sum += signal[(i-2+j)%N]*filter_coefficients[j];
        }
        filtered_signal[i] = sum;
    }

    // Print the original and filtered signals
    printf("Original signal:\n");
    for(int i=0; i<N; i++) {
        printf("%f ", signal[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for(int i=0; i<N; i++) {
        printf("%f ", filtered_signal[i]);
    }
    printf("\n");

    return 0;
}