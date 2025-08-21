//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 1000
#define SAMPLE_INTERVAL 1.0

double samples[NUM_SAMPLES];
int sample_index = 0;
double sum = 0.0;
double average = 0.0;
double min = 1000.0;
double max = -1000.0;

void sample_temperature() {
    double temperature = rand() % 100;
    samples[sample_index] = temperature;
    sum += temperature;
    if (sample_index == 0) {
        min = temperature;
        max = temperature;
    } else {
        if (temperature < min) {
            min = temperature;
        }
        if (temperature > max) {
            max = temperature;
        }
    }
    sample_index = (sample_index + 1) % NUM_SAMPLES;
}

void print_statistics() {
    double variance = 0.0;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        variance += pow(samples[i] - average, 2.0);
    }
    variance /= NUM_SAMPLES;
    printf("Average temperature: %.2f\n", average);
    printf("Minimum temperature: %.2f\n", min);
    printf("Maximum temperature: %.2f\n", max);
    printf("Standard deviation: %.2f\n", sqrt(variance));
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sample_temperature();
    }
    average = sum / NUM_SAMPLES;
    print_statistics();
    return 0;
}