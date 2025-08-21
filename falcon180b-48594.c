//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 100

int main() {
    double temperatures[NUM_SAMPLES];
    int i;
    time_t start_time, end_time;

    // Initialize temperatures array to zero
    for (i = 0; i < NUM_SAMPLES; i++) {
        temperatures[i] = 0;
    }

    // Get start time
    time(&start_time);

    // Loop to take temperature samples
    for (i = 0; i < NUM_SAMPLES; i++) {
        // Simulate temperature reading (in Celsius)
        temperatures[i] = rand() % 41 - 20;

        // Print current temperature
        printf("Current temperature: %.2f°C\n", temperatures[i]);

        // Wait for 1 second before taking next sample
        sleep(1);
    }

    // Get end time
    time(&end_time);

    // Calculate total time taken for sampling
    double total_time = difftime(end_time, start_time);

    // Calculate average temperature
    double average_temperature = 0;
    for (i = 0; i < NUM_SAMPLES; i++) {
        average_temperature += temperatures[i];
    }
    average_temperature /= NUM_SAMPLES;

    // Print average temperature and total time taken for sampling
    printf("Average temperature: %.2f°C\n", average_temperature);
    printf("Total time taken for sampling: %.2f seconds\n", total_time);

    return 0;
}