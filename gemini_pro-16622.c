//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the input signal
#define SIGNAL_LENGTH 100
float input_signal[SIGNAL_LENGTH];

// Define the filter coefficients
#define FILTER_LENGTH 11
float filter_coefficients[FILTER_LENGTH] = {
    0.05, 0.1, 0.15, 0.2, 0.25, 0.3, 0.25, 0.2, 0.15, 0.1, 0.05
};

// Function to generate a sine wave
void generate_sine_wave(float *signal, int length, float frequency, float sampling_rate) {
    for (int i = 0; i < length; i++) {
        signal[i] = sin(2 * M_PI * frequency * i / sampling_rate);
    }
}

// Function to apply a filter to a signal
void apply_filter(float *signal, int signal_length, float *filter_coefficients, int filter_length) {
    for (int i = 0; i < signal_length; i++) {
        float filtered_value = 0;
        for (int j = 0; j < filter_length; j++) {
            if (i - j >= 0) {
                filtered_value += signal[i - j] * filter_coefficients[j];
            }
        }
        signal[i] = filtered_value;
    }
}

// Function to calculate the root mean square (RMS) of a signal
float calculate_rms(float *signal, int length) {
    float sum = 0;
    for (int i = 0; i < length; i++) {
        sum += signal[i] * signal[i];
    }
    return sqrt(sum / length);
}

// Main function
int main() {
    // Generate a sine wave with a frequency of 10 Hz and a sampling rate of 100 Hz
    generate_sine_wave(input_signal, SIGNAL_LENGTH, 10, 100);

    // Apply the filter to the input signal
    apply_filter(input_signal, SIGNAL_LENGTH, filter_coefficients, FILTER_LENGTH);

    // Calculate the RMS of the input and filtered signals
    float input_signal_rms = calculate_rms(input_signal, SIGNAL_LENGTH);
    float filtered_signal_rms = calculate_rms(input_signal, SIGNAL_LENGTH);

    // Print the RMS values
    printf("Input signal RMS: %.3f\n", input_signal_rms);
    printf("Filtered signal RMS: %.3f\n", filtered_signal_rms);

    return 0;
}