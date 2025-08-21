//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100  // Sample rate in Hz
#define DURATION 5          // Duration in seconds
#define PI 3.14159265358979323846
#define NUM_SAMPLES (SAMPLE_RATE * DURATION)

typedef struct {
    double *buffer;
    int length;
} Signal;

void generate_sine_wave(Signal *signal, double frequency, double amplitude) {
    for (int i = 0; i < signal->length; i++) {
        signal->buffer[i] = amplitude * sin(2 * PI * frequency * (i / (double)SAMPLE_RATE));
    }
}

void print_signal(Signal *signal) {
    for (int i = 0; i < signal->length; i++) {
        printf("%.4f\n", signal->buffer[i]);
    }
}

void apply_gain(Signal *signal, double gain) {
    for (int i = 0; i < signal->length; i++) {
        signal->buffer[i] *= gain;
    }
}

void low_pass_filter(Signal *signal, double cutoff) {
    double rc = 1.0 / (cutoff * 2 * PI);
    double dt = 1.0 / SAMPLE_RATE;
    double alpha = dt / (rc + dt);
    
    // Perform non-causal filtering
    for (int i = 1; i < signal->length; i++) {
        signal->buffer[i] = signal->buffer[i - 1] + (alpha * (signal->buffer[i] - signal->buffer[i - 1]));
    }
}

void shape_shift(Signal *signal, double base_frequency) {
    for (int i = 0; i < signal->length; i++) {
        double modulator = 0.5 + 0.5 * sin(2 * PI * base_frequency * (i / (double)SAMPLE_RATE));
        signal->buffer[i] *= modulator; // Change amplitude based on modulating sine wave
    }
}

void free_signal(Signal *signal) {
    free(signal->buffer);
    signal->buffer = NULL;
}

int main() {
    Signal mySignal;
    mySignal.length = NUM_SAMPLES;
    mySignal.buffer = (double *)malloc(mySignal.length * sizeof(double));
    
    // Generate a sine wave signal
    generate_sine_wave(&mySignal, 440.0, 0.5); // A4 tone at 440 Hz
    
    // Apply gain
    apply_gain(&mySignal, 1.5);
    
    // Apply low-pass filter
    low_pass_filter(&mySignal, 1000.0);
    
    // Shape shift the signal
    shape_shift(&mySignal, 0.1); // Base frequency for modulation
    
    // Print the processed signal to stdout
    print_signal(&mySignal);
    
    // Clean up
    free_signal(&mySignal);
    
    return 0;
}