//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: automated
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
#define SAMPLE_RATE 1000
#define SIGNAL_FREQUENCY 5
#define DURATION 1.0
#define FILTER_ORDER 4
#define NUM_SAMPLES (int)(SAMPLE_RATE * DURATION)

float sine_wave[NUM_SAMPLES];
float fir_coeffs[FILTER_ORDER + 1] = {0.2, 0.2, 0.2, 0.2, 0.2}; // Example coefficients
float filtered_signal[NUM_SAMPLES];

void generate_sine_wave() {
    for (int n = 0; n < NUM_SAMPLES; n++) {
        sine_wave[n] = sinf(2 * PI * SIGNAL_FREQUENCY * n / SAMPLE_RATE);
    }
}

void apply_fir_filter() {
    for (int n = 0; n < NUM_SAMPLES; n++) {
        filtered_signal[n] = 0.0;
        for (int k = 0; k <= FILTER_ORDER; k++) {
            if (n >= k) {
                filtered_signal[n] += fir_coeffs[k] * sine_wave[n - k];
            }
        }
    }
}

void save_to_file(const char *filename, float *signal, int length) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }
    for (int n = 0; n < length; n++) {
        fprintf(file, "%d %f\n", n, signal[n]);
    }
    fclose(file);
}

int main() {
    generate_sine_wave();
    
    apply_fir_filter();
    
    save_to_file("sine_wave.txt", sine_wave, NUM_SAMPLES);
    save_to_file("filtered_signal.txt", filtered_signal, NUM_SAMPLES);
    
    printf("Sine wave and filtered signal generated and saved to files.\n");
    printf("Use gnuplot to visualize the results:\n");
    printf("plot 'sine_wave.txt' with lines title 'Sine Wave', 'filtered_signal.txt' with lines title 'Filtered Signal'\n");
    
    return 0;
}