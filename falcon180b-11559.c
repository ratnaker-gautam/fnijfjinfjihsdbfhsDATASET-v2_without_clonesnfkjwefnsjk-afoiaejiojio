//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA 1000000
#define MAX_SAMPLES 100

double data[MAX_DATA];
double samples[MAX_SAMPLES];

int main() {

    srand(time(NULL));

    // Generate random data
    for (int i = 0; i < MAX_DATA; i++) {
        data[i] = rand() % 1000;
    }

    // Take random samples
    for (int i = 0; i < MAX_SAMPLES; i++) {
        int index = rand() % MAX_DATA;
        samples[i] = data[index];
    }

    // Calculate mean
    double mean = 0.0;
    for (int i = 0; i < MAX_SAMPLES; i++) {
        mean += samples[i];
    }
    mean /= MAX_SAMPLES;

    // Calculate standard deviation
    double variance = 0.0;
    for (int i = 0; i < MAX_SAMPLES; i++) {
        variance += pow(samples[i] - mean, 2);
    }
    variance /= MAX_SAMPLES;
    double std_dev = sqrt(variance);

    // Calculate confidence interval
    double alpha = 0.05;
    double z = 1.96; // for 95% confidence
    double margin_of_error = z * std_dev / sqrt(MAX_SAMPLES);

    // Print results
    printf("Mean: %.2f\n", mean);
    printf("Standard Deviation: %.2f\n", std_dev);
    printf("Confidence Interval (95%): [%.2f, %.2f]\n", mean - margin_of_error, mean + margin_of_error);

    return 0;
}