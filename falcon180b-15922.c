//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 1000 // Maximum number of samples to store
#define SAMPLE_INTERVAL 1 // Interval between samples in seconds

typedef struct {
    int value; // Temperature value
    time_t timestamp; // Timestamp of the sample
} Sample;

int main() {
    Sample samples[MAX_SAMPLES]; // Array to store samples
    int num_samples = 0; // Number of samples taken
    int i;
    double avg_temp = 0.0; // Average temperature
    double max_temp = -1000.0; // Maximum temperature
    double min_temp = 1000.0; // Minimum temperature

    srand(time(NULL)); // Seed the random number generator with the current time

    for (i = 0; i < MAX_SAMPLES; i++) {
        samples[i].value = rand() % 500 - 250; // Generate a random temperature between -250 and 250
        samples[i].timestamp = time(NULL); // Set the timestamp to the current time
    }

    while (num_samples < MAX_SAMPLES) {
        sleep(SAMPLE_INTERVAL); // Wait for the sample interval

        samples[num_samples].value = rand() % 500 - 250; // Generate a random temperature between -250 and 250
        samples[num_samples].timestamp = time(NULL); // Set the timestamp to the current time

        num_samples++; // Increase the number of samples taken
    }

    // Calculate the average temperature
    for (i = 0; i < MAX_SAMPLES; i++) {
        avg_temp += samples[i].value;
    }

    avg_temp /= MAX_SAMPLES;

    // Find the maximum and minimum temperatures
    for (i = 0; i < MAX_SAMPLES; i++) {
        if (samples[i].value > max_temp) {
            max_temp = samples[i].value;
        }

        if (samples[i].value < min_temp) {
            min_temp = samples[i].value;
        }
    }

    // Print the results
    printf("Average temperature: %.2f\n", avg_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Minimum temperature: %.2f\n", min_temp);

    return 0;
}