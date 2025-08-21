//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100 // Samples per second
#define DURATION 2.0 // Duration in seconds
#define FREQ 440 // Frequency of the sine wave (A4 note)

typedef struct {
    double *data;
    size_t length;
} Signal;

Signal *create_signal(size_t length) {
    Signal *signal = (Signal *)malloc(sizeof(Signal));
    if (!signal) {
        perror("Failed to allocate memory for signal");
        exit(EXIT_FAILURE);
    }
    signal->data = (double *)malloc(length * sizeof(double));
    if (!signal->data) {
        perror("Failed to allocate memory for signal data");
        free(signal);
        exit(EXIT_FAILURE);
    }
    signal->length = length;
    return signal;
}

void destroy_signal(Signal *signal) {
    free(signal->data);
    free(signal);
}

void generate_sine_wave(Signal *signal, double frequency) {
    for (size_t i = 0; i < signal->length; i++) {
        signal->data[i] = sin(2.0 * M_PI * frequency * (i / (double)SAMPLE_RATE));
    }
}

Signal *low_pass_filter(Signal *input_signal, double cutoff_frequency) {
    Signal *output_signal = create_signal(input_signal->length);
    double RC = 1.0 / (cutoff_frequency * 2 * M_PI);
    double dt = 1.0 / SAMPLE_RATE;
    double alpha = dt / (RC + dt);

    output_signal->data[0] = input_signal->data[0]; // First sample remains unchanged
    for (size_t i = 1; i < input_signal->length; i++) {
        output_signal->data[i] = output_signal->data[i - 1] + alpha * (input_signal->data[i] - output_signal->data[i - 1]);
    }

    return output_signal;
}

void print_signal(Signal *signal) {
    for (size_t i = 0; i < signal->length; i++) {
        printf("%f\n", signal->data[i]);
    }
}

int main() {
    size_t num_samples = (size_t)(DURATION * SAMPLE_RATE);
    Signal *sine_wave = create_signal(num_samples);

    // Generate sine wave
    generate_sine_wave(sine_wave, FREQ);

    // Apply low-pass filter
    double cutoff_frequency = 2000.0; // 2kHz
    Signal *filtered_signal = low_pass_filter(sine_wave, cutoff_frequency);

    // Print original and filtered signals
    printf("Original Sine Wave:\n");
    print_signal(sine_wave);
    printf("\nFiltered Signal:\n");
    print_signal(filtered_signal);

    // Cleanup
    destroy_signal(sine_wave);
    destroy_signal(filtered_signal);

    return 0;
}