//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 1000
#define TEMP_SAMPLE_INTERVAL 1 // in seconds

int main() {
    int temp_samples[MAX_TEMP_SAMPLES];
    int temp_sample_count = 0;
    double avg_temp = 0.0;
    double max_temp = -9999.0;
    double min_temp = 9999.0;
    double temp_delta = 0.0;
    int temp_delta_count = 0;
    time_t start_time;

    // initialize random seed
    srand(time(NULL));

    // initialize temperature array with random values
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        temp_samples[i] = rand() % 100; // random temperature between 0 and 99 degrees Celsius
    }

    // simulate temperature sensor data collection
    while (temp_sample_count < MAX_TEMP_SAMPLES) {
        time(&start_time);
        while (difftime(start_time, time(NULL)) < TEMP_SAMPLE_INTERVAL) {
            // do nothing, wait for interval to pass
        }
        temp_samples[temp_sample_count] = rand() % 100; // random temperature between 0 and 99 degrees Celsius
        temp_sample_count++;
    }

    // calculate average temperature
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        avg_temp += temp_samples[i];
    }
    avg_temp /= MAX_TEMP_SAMPLES;

    // calculate maximum and minimum temperatures
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        if (temp_samples[i] > max_temp) {
            max_temp = temp_samples[i];
        }
        if (temp_samples[i] < min_temp) {
            min_temp = temp_samples[i];
        }
    }

    // calculate temperature delta
    for (int i = 0; i < MAX_TEMP_SAMPLES - 1; i++) {
        temp_delta += abs(temp_samples[i] - temp_samples[i+1]);
        temp_delta_count++;
    }
    temp_delta /= temp_delta_count;

    printf("Average temperature: %.2f degrees Celsius\n", avg_temp);
    printf("Maximum temperature: %.2f degrees Celsius\n", max_temp);
    printf("Minimum temperature: %.2f degrees Celsius\n", min_temp);
    printf("Temperature delta: %.2f degrees Celsius\n", temp_delta);

    return 0;
}