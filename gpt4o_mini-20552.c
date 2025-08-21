//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_RATE 44100
#define DURATION 1.0
#define FREQUENCY 440.0 // A4 pitch
#define MAX_NOISE 0.5

void generate_signal(double *signal, int size, double frequency, double sample_rate) {
    for (int i = 0; i < size; i++) {
        signal[i] = sin(2 * M_PI * frequency * (i / sample_rate));
    }
}

void add_noise(double *signal, int size, double max_noise) {
    for (int i = 0; i < size; i++) {
        double noise = ((double)rand() / RAND_MAX) * 2.0 * max_noise - max_noise; // Uniform noise in range [-max_noise, max_noise]
        signal[i] += noise;
    }
}

double mean(const double *signal, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += signal[i];
    }
    return sum / size;
}

double variance(const double *signal, int size, double mean_value) {
    double var = 0.0;
    for (int i = 0; i < size; i++) {
        var += (signal[i] - mean_value) * (signal[i] - mean_value);
    }
    return var / size;
}

double standard_deviation(double variance_value) {
    return sqrt(variance_value);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int size = (int)(SAMPLE_RATE * DURATION);
    double *signal = malloc(size * sizeof(double));

    if (signal == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Generate sinusoidal signal
    generate_signal(signal, size, FREQUENCY, SAMPLE_RATE);

    // Add noise to the signal
    add_noise(signal, size, MAX_NOISE);

    // Calculate statistical properties
    double mean_value = mean(signal, size);
    double var_value = variance(signal, size, mean_value);
    double sd_value = standard_deviation(var_value);

    // Output results
    printf("Statistical Analysis of Noisy Signal:\n");
    printf("Mean:               %f\n", mean_value);
    printf("Variance:           %f\n", var_value);
    printf("Standard Deviation: %f\n", sd_value);

    // Cleanup
    free(signal);
    return 0;
}