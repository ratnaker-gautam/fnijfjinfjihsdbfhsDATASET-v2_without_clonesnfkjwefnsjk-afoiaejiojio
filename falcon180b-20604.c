//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_SAMPLES 100
#define MAX_INTERVAL_MS 1000

struct sample {
    double timestamp;
    double value;
};

double calculate_mean(struct sample *samples, int num_samples) {
    double sum = 0;
    for (int i = 0; i < num_samples; i++) {
        sum += samples[i].value;
    }
    return sum / num_samples;
}

double calculate_variance(struct sample *samples, int num_samples) {
    double mean = calculate_mean(samples, num_samples);
    double sum_squares = 0;
    for (int i = 0; i < num_samples; i++) {
        sum_squares += pow(samples[i].value - mean, 2);
    }
    return sum_squares / num_samples;
}

void print_stats(struct sample *samples, int num_samples) {
    double mean = calculate_mean(samples, num_samples);
    double variance = calculate_variance(samples, num_samples);
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
}

int main() {
    struct sample samples[MAX_SAMPLES];
    int num_samples = 0;
    double last_value = 0;
    double variance_threshold = 100; // adjust as needed

    while (1) {
        double current_value = rand() % 100; // simulate random network traffic
        if (num_samples == MAX_SAMPLES) {
            num_samples = 0;
        }
        samples[num_samples].timestamp = time(NULL);
        samples[num_samples].value = current_value;
        num_samples++;

        double variance = calculate_variance(samples, num_samples);
        if (variance > variance_threshold) {
            printf("Network quality degraded. Current variance: %.2f\n", variance);
        }

        if (num_samples == MAX_SAMPLES) {
            print_stats(samples, num_samples);
            num_samples = 0;
        }

        last_value = current_value;
        sleep(1);
    }

    return 0;
}