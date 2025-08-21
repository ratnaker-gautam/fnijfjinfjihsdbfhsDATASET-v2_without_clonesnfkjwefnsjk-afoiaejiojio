//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

// Number of samples
#define N 1024
// Sampling frequency
#define FS 44100
// Cut-off frequency for low-pass filter
#define FC 1000.0

// Global arrays for input and output signals
double input_signal[N];
double output_signal[N];

// Low-pass filter coefficients
double a0, a1, b1;
double prev_output = 0.0;

// Function to generate a sine wave signal
void *generate_signal(void *arg) {
    for (int n = 0; n < N; n++) {
        input_signal[n] = sin(2 * M_PI * 440.0 * n / FS);  // A4 tone
    }
    return NULL;
}

// Function to apply the low-pass filter to the input signal
void *apply_filter(void *arg) {
    // Calculate filter coefficients
    double dt = 1.0 / FS;
    double RC = 1.0 / (2 * M_PI * FC);
    double alpha = dt / (RC + dt);
    a0 = alpha;
    a1 = 0.0; // No feedback for this simple filter
    b1 = 1.0 - alpha;

    for (int n = 0; n < N; n++) {
        output_signal[n] = (a0 * input_signal[n]) + (a1 * prev_output);
        prev_output = output_signal[n];
    }
    return NULL;
}

// Function to save the output signal to a file
void *save_output(void *arg) {
    FILE *file = fopen("output_signal.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    for (int n = 0; n < N; n++) {
        fprintf(file, "%f\n", output_signal[n]);
    }

    fclose(file);
    return NULL;
}

int main() {
    pthread_t thread1, thread2, thread3;

    // Create threads
    pthread_create(&thread1, NULL, generate_signal, NULL);
    pthread_create(&thread2, NULL, apply_filter, NULL);
    pthread_create(&thread3, NULL, save_output, NULL);

    // Wait for threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("Signal processing completed. Output saved to output_signal.txt\n");
    return 0;
}