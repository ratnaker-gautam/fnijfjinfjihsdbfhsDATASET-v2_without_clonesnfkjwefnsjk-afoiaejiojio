//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100
#define PI 3.14159265

typedef struct {
    double *samples;
    int num_samples;
} Signal;

void generate_signal(Signal *signal) {
    signal->num_samples = NUM_SAMPLES;
    signal->samples = (double *)malloc(signal->num_samples * sizeof(double));
    if (!signal->samples) {
        perror("Failed to allocate memory for samples");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < signal->num_samples; i++) {
        signal->samples[i] = 0.5 * sin(2 * PI * 440 * (i / (double)SAMPLE_RATE)); // A4 note (440 Hz)
    }
}

void apply_bandpass_filter(Signal *signal, double low_cut, double high_cut) {
    double *filtered_samples = (double *)malloc(signal->num_samples * sizeof(double));
    if (!filtered_samples) {
        perror("Failed to allocate memory for filtered samples");
        exit(EXIT_FAILURE);
    }

    double alpha_low = 2 * PI * low_cut / SAMPLE_RATE;
    double alpha_high = 2 * PI * high_cut / SAMPLE_RATE;
    double a0 = 1.0, a1 = 0.0, a2 = 0.0, b1 = 0.0, b2 = 0.0;
    double prev_x1 = 0.0, prev_x2 = 0.0;  // Previous inputs
    double prev_y1 = 0.0, prev_y2 = 0.0;  // Previous outputs

    for (int i = 0; i < signal->num_samples; i++) {
        double x = signal->samples[i];
        
        // Band-pass filter equations
        double y = (a0 / a1) * x + (b1 / a1) * prev_y1 + (b2 / a1) * prev_y2 - (prev_x1 + prev_x2);
        filtered_samples[i] = y;

        // Update previous values
        prev_x2 = prev_x1;
        prev_x1 = x;
        prev_y2 = prev_y1;
        prev_y1 = y;
    }

    free(signal->samples); // Free old samples
    signal->samples = filtered_samples; // Point to filtered samples
}

void print_signal(Signal *signal) {
    for (int i = 0; i < signal->num_samples; i++) {
        printf("%lf\n", signal->samples[i]);
    }
}

void free_signal(Signal *signal) {
    free(signal->samples);
}

int main() {
    printf("Welcome to the Mind-Bending Digital Equalizer\n");
    
    Signal signal;
    generate_signal(&signal);

    printf("Applying band-pass filter from 300Hz to 3000Hz...\n");
    apply_bandpass_filter(&signal, 300, 3000);

    printf("Print filtered signal:\n");
    print_signal(&signal);

    free_signal(&signal);
    return 0;
}