//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 1000         // Sample rate in Hz
#define SIGNAL_FREQ 5            // Frequency of the sine wave in Hz
#define NOISE_AMPLITUDE 0.5      // Amplitude of the noise
#define FILTER_COEFF 0.1         // Low-pass filter coefficient
#define NUM_SAMPLES 100          // Number of samples to generate

void generate_signal(double *signal, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        signal[i] = sin(2 * M_PI * SIGNAL_FREQ * (i / (double)SAMPLE_RATE));
    }
}

void add_noise(double *signal, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        double noise = ((double)rand() / RAND_MAX) * 2 * NOISE_AMPLITUDE - NOISE_AMPLITUDE; // Noise between -NOISE_AMPLITUDE and NOISE_AMPLITUDE
        signal[i] += noise;
    }
}

void apply_low_pass_filter(double *signal, double *filtered_signal, int num_samples) {
    filtered_signal[0] = signal[0];  // Initial value
    for (int i = 1; i < num_samples; i++) {
        filtered_signal[i] = (FILTER_COEFF * signal[i]) + ((1 - FILTER_COEFF) * filtered_signal[i - 1]);
    }
}

void print_signals(double *original, double *noisy, double *filtered, int num_samples) {
    printf("Sample\tOriginal\tNoisy\tFiltered\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%d\t%.4f\t%.4f\t%.4f\n", i, original[i], noisy[i], filtered[i]);
    }
}

int main() {
    double original_signal[NUM_SAMPLES];
    double noisy_signal[NUM_SAMPLES];
    double filtered_signal[NUM_SAMPLES];

    // Seed random number generator
    srand(42);

    // Generate original signal
    generate_signal(original_signal, NUM_SAMPLES);

    // Copy original signal to noisy signal
    for (int i = 0; i < NUM_SAMPLES; i++) {
        noisy_signal[i] = original_signal[i];
    }

    // Add noise to the signal
    add_noise(noisy_signal, NUM_SAMPLES);

    // Apply low-pass filter to the noisy signal
    apply_low_pass_filter(noisy_signal, filtered_signal, NUM_SAMPLES);

    // Print the original, noisy, and filtered signals
    print_signals(original_signal, noisy_signal, filtered_signal, NUM_SAMPLES);

    return 0;
}