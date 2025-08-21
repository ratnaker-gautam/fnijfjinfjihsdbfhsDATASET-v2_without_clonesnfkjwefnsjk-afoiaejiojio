//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define SIGNAL_FREQ 440.0
#define PI 3.14159265358979323846
#define FILTER_ORDER 5
#define NUM_SAMPLES 1000

typedef struct {
    double input[NUM_SAMPLES];
    double output[NUM_SAMPLES];
    double coefficients[FILTER_ORDER + 1];
} FIRFilter;

void initializeFIRFilter(FIRFilter *filter, double *coefficients) {
    for (int i = 0; i <= FILTER_ORDER; i++) {
        filter->coefficients[i] = coefficients[i];
    }
}

void processSignal(FIRFilter *filter) {
    for (int n = 0; n < NUM_SAMPLES; n++) {
        filter->output[n] = 0.0;
        for (int k = 0; k <= FILTER_ORDER; k++) {
            if ((n - k) >= 0) {
                filter->output[n] += filter->coefficients[k] * filter->input[n - k];
            }
        }
    }
}

void generateSineWave(FIRFilter *filter) {
    for (int n = 0; n < NUM_SAMPLES; n++) {
        filter->input[n] = 0.5 * sin(2 * PI * SIGNAL_FREQ * n / SAMPLE_RATE);
    }
}

void printSignal(const char *title, double *signal) {
    printf("%s:\n", title);
    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", signal[i]);
    }
}

int main() {
    FIRFilter filter;

    // Basic FIR filter coefficients for low-pass filter
    double coefficients[FILTER_ORDER + 1] = {
        0.2, 0.2, 0.2, 0.2, 0.2, // Simple averaging filter
    };

    // Initialize filter
    initializeFIRFilter(&filter, coefficients);

    // Generate sine wave
    generateSineWave(&filter);

    // Process the signal through the FIR filter
    processSignal(&filter);
    
    // Print Input and Output Signals
    printSignal("Input Signal (Sine Wave)", filter.input);
    printSignal("Output Signal (Filtered)", filter.output);

    return 0;
}