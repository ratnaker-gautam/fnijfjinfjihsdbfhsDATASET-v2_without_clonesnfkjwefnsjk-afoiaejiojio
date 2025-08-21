//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 100
#define SAMPLE_INTERVAL_SECONDS 1

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureSample;

void record_temperature_sample(double temperature) {
    TemperatureSample sample = {temperature, time(NULL)};
    printf("Recorded temperature sample: %.2f\n", temperature);
    fflush(stdout);
}

void print_temperature_history() {
    TemperatureSample samples[NUM_SAMPLES];
    int num_samples = 0;

    FILE *history_file = fopen("temperature_history.txt", "r");

    if (history_file!= NULL) {
        while (fscanf(history_file, "%.2f %lu\n", &samples[num_samples].temperature, &samples[num_samples].timestamp) == 2 && num_samples < NUM_SAMPLES) {
            num_samples++;
        }

        fclose(history_file);
    }

    if (num_samples > 0) {
        printf("Temperature history:\n");
        for (int i = num_samples - 1; i >= 0; i--) {
            time_t timestamp_diff = difftime(time(NULL), samples[i].timestamp);

            if (timestamp_diff > SAMPLE_INTERVAL_SECONDS) {
                printf("%.2f %s ago\n", samples[i].temperature, ctime(&samples[i].timestamp));
            }
        }
    } else {
        printf("No temperature history found.\n");
    }
}

int main() {
    srand(time(NULL));

    double current_temperature = rand() % 101;

    while (1) {
        current_temperature += rand() % 11 - 5;

        if (current_temperature < 0) {
            current_temperature = 0;
        } else if (current_temperature > 100) {
            current_temperature = 100;
        }

        record_temperature_sample(current_temperature);

        sleep(SAMPLE_INTERVAL_SECONDS);
    }

    return 0;
}