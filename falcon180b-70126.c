//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 1000

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureSample;

int main() {
    TemperatureSample tempSamples[MAX_TEMP_SAMPLES];
    int sampleCount = 0;
    float avgTemp = 0.0;
    float minTemp = 100.0;
    float maxTemp = -100.0;

    srand(time(0));

    // Initialize the temperature samples with some random data
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        tempSamples[i].timestamp = time(0);
        tempSamples[i].temperature = rand() % 100;
    }

    // Print the initial temperature readings
    printf("Initial Temperature Readings:\n");
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        printf("Sample %d: Temperature = %.2f\n", i+1, tempSamples[i].temperature);
    }

    // Simulate temperature changes over time
    for (int i = 0; i < 5000; i++) {
        int sampleIndex = rand() % MAX_TEMP_SAMPLES;
        tempSamples[sampleIndex].temperature = rand() % 100;
        tempSamples[sampleIndex].timestamp = time(0);

        if (sampleCount >= MAX_TEMP_SAMPLES) {
            // Remove the oldest sample to make room for the new one
            sampleCount--;
        }

        sampleCount++;
    }

    // Print the final temperature readings
    printf("\nFinal Temperature Readings:\n");
    for (int i = 0; i < sampleCount; i++) {
        printf("Sample %d: Temperature = %.2f\n", i+1, tempSamples[i].temperature);
    }

    // Calculate the average temperature
    for (int i = 0; i < sampleCount; i++) {
        avgTemp += tempSamples[i].temperature;
    }
    avgTemp /= sampleCount;

    // Find the minimum and maximum temperatures
    for (int i = 0; i < sampleCount; i++) {
        if (tempSamples[i].temperature < minTemp) {
            minTemp = tempSamples[i].temperature;
        }
        if (tempSamples[i].temperature > maxTemp) {
            maxTemp = tempSamples[i].temperature;
        }
    }

    // Print the final statistics
    printf("\nAverage Temperature: %.2f\n", avgTemp);
    printf("Minimum Temperature: %.2f\n", minTemp);
    printf("Maximum Temperature: %.2f\n", maxTemp);

    return 0;
}