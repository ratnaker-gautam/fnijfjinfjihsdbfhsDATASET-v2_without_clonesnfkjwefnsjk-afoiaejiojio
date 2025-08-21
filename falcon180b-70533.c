//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100
#define SAMPLE_INTERVAL (5) // In seconds

typedef struct {
    time_t timestamp;
    float temperature;
} TempSample;

int main() {
    TempSample tempSamples[MAX_TEMP_SAMPLES];
    int numSamples = 0;
    float avgTemp = 0.0;
    float minTemp = 100.0;
    float maxTemp = 0.0;
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Start temperature monitoring loop
    while (1) {
        // Take a temperature sample
        TempSample sample = {time(NULL), (float)rand() / RAND_MAX * 50.0 - 25.0};
        tempSamples[numSamples++] = sample;

        // Check if we have reached the maximum number of samples
        if (numSamples >= MAX_TEMP_SAMPLES) {
            numSamples = 0;
        }

        // Calculate average, min, and max temperatures
        avgTemp = 0.0;
        minTemp = 100.0;
        maxTemp = 0.0;
        for (i = 0; i < numSamples; i++) {
            avgTemp += tempSamples[i].temperature;
            if (tempSamples[i].temperature < minTemp) {
                minTemp = tempSamples[i].temperature;
            }
            if (tempSamples[i].temperature > maxTemp) {
                maxTemp = tempSamples[i].temperature;
            }
        }
        avgTemp /= numSamples;

        // Print temperature statistics
        printf("Average temperature: %.2f°C\n", avgTemp);
        printf("Minimum temperature: %.2f°C\n", minTemp);
        printf("Maximum temperature: %.2f°C\n", maxTemp);
        printf("\n");

        // Wait for next sample interval
        sleep(SAMPLE_INTERVAL);
    }

    return 0;
}