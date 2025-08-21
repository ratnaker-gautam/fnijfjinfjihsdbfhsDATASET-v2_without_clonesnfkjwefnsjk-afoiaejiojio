//Code Llama-13B DATASET v1.0 Category: Temperature monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <math.h>

#define RADIUS 10
#define TEMPERATURE_RANGE 100
#define TOTAL_SAMPLES 1000
#define SEED 123456789

void generate_temperature_samples(double *samples, int n);
void print_temperature_stats(double *samples, int n);

int main(void) {
    double samples[TOTAL_SAMPLES];

    generate_temperature_samples(samples, TOTAL_SAMPLES);
    print_temperature_stats(samples, TOTAL_SAMPLES);

    return 0;
}

void generate_temperature_samples(double *samples, int n) {
    int i;
    srand(SEED);

    for (i = 0; i < n; i++) {
        samples[i] = RADIUS + (TEMPERATURE_RANGE * (rand() / (RAND_MAX + 1.0)));
    }
}

void print_temperature_stats(double *samples, int n) {
    int i;
    double min, max, sum, mean, stddev;

    min = max = sum = mean = stddev = 0.0;

    for (i = 0; i < n; i++) {
        if (i == 0) {
            min = max = samples[i];
        } else {
            if (samples[i] < min) {
                min = samples[i];
            } else if (samples[i] > max) {
                max = samples[i];
            }
        }
        sum += samples[i];
    }

    mean = sum / n;

    for (i = 0; i < n; i++) {
        stddev += pow(samples[i] - mean, 2);
    }

    stddev = sqrt(stddev / n);

    printf("Min: %.2f\n", min);
    printf("Max: %.2f\n", max);
    printf("Mean: %.2f\n", mean);
    printf("Stddev: %.2f\n", stddev);
}