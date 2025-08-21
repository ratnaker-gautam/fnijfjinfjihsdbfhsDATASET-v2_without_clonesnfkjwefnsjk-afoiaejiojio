//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 1000
#define SAMPLE_INTERVAL_MS 1000

struct Sample {
    time_t timestamp;
    double temperature;
};

int main() {
    FILE *fp;
    struct Sample samples[MAX_SAMPLES];
    int sample_count = 0;
    double avg_temperature = 0.0;
    double max_temperature = -1.0;
    double min_temperature = 1.0;

    fp = fopen("temperature.csv", "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fprintf(fp, "Timestamp,Temperature\n");

    while (1) {
        struct Sample sample;
        sample.timestamp = time(NULL);
        sample.temperature = rand() % 100;

        fprintf(fp, "%ld,%.2f\n", sample.timestamp, sample.temperature);
        fflush(fp);

        if (sample_count >= MAX_SAMPLES) {
            sample_count = 0;
        }

        samples[sample_count++] = sample;

        avg_temperature = 0.0;
        max_temperature = -1.0;
        min_temperature = 1.0;

        for (int i = 0; i < sample_count; i++) {
            avg_temperature += samples[i].temperature;

            if (samples[i].temperature > max_temperature) {
                max_temperature = samples[i].temperature;
            }

            if (samples[i].temperature < min_temperature) {
                min_temperature = samples[i].temperature;
            }
        }

        avg_temperature /= sample_count;

        printf("Average temperature: %.2f\n", avg_temperature);
        printf("Max temperature: %.2f\n", max_temperature);
        printf("Min temperature: %.2f\n", min_temperature);

        sleep(SAMPLE_INTERVAL_MS / 1000);
    }

    return 0;
}