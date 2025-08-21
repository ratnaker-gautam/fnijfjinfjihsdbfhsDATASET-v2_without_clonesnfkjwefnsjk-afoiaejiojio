//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 1000
#define SAMPLE_RATE 1000

struct sample {
    time_t timestamp;
    double temperature;
};

int main() {
    int i, j;
    double sum = 0.0;
    double mean = 0.0;
    double variance = 0.0;
    double standard_deviation = 0.0;
    double min_temperature = 9999.9;
    double max_temperature = 0.0;
    double range = 0.0;
    struct sample samples[MAX_SAMPLES];

    srand(time(NULL));

    for (i = 0; i < MAX_SAMPLES; i++) {
        samples[i].timestamp = time(NULL);
        samples[i].temperature = rand() % 100 + 1;
        sum += samples[i].temperature;
    }

    mean = sum / MAX_SAMPLES;
    for (i = 0; i < MAX_SAMPLES; i++) {
        variance += pow(samples[i].temperature - mean, 2);
    }

    standard_deviation = sqrt(variance / MAX_SAMPLES);
    for (i = 0; i < MAX_SAMPLES; i++) {
        if (samples[i].temperature < min_temperature) {
            min_temperature = samples[i].temperature;
        }
        if (samples[i].temperature > max_temperature) {
            max_temperature = samples[i].temperature;
        }
    }

    range = max_temperature - min_temperature;

    printf("Mean temperature: %.2f\n", mean);
    printf("Standard deviation: %.2f\n", standard_deviation);
    printf("Range: %.2f\n", range);

    return 0;
}