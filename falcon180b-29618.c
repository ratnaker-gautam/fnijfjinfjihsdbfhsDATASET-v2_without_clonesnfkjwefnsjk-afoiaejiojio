//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 1000
#define SAMPLE_INTERVAL_MS 1000

int main() {
    double temperatures[NUM_SAMPLES];
    int num_samples = 0;
    time_t start_time, end_time;
    double avg_temperature = 0.0;
    double max_temperature = -1000.0;
    double min_temperature = 1000.0;

    srand(time(NULL));

    printf("Starting temperature monitor...\n");
    fflush(stdout);

    time(&start_time);

    while (num_samples < NUM_SAMPLES) {
        double temperature = rand() % 100;
        temperatures[num_samples] = temperature;
        num_samples++;

        if (temperature > max_temperature) {
            max_temperature = temperature;
        }

        if (temperature < min_temperature) {
            min_temperature = temperature;
        }

        avg_temperature += temperature;

        time(&end_time);
        if (difftime(end_time, start_time) >= SAMPLE_INTERVAL_MS) {
            break;
        }
    }

    printf("Temperature monitor complete.\n");
    printf("Average temperature: %.2f\n", avg_temperature / num_samples);
    printf("Maximum temperature: %.2f\n", max_temperature);
    printf("Minimum temperature: %.2f\n", min_temperature);

    return 0;
}