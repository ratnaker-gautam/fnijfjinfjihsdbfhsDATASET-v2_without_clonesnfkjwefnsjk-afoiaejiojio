//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL 1 // in seconds

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureSample;

int main() {
    TemperatureSample samples[MAX_SAMPLES];
    int sampleCount = 0;
    double currentTemperature = 0.0;
    time_t currentTime = time(NULL);
    double averageTemperature = 0.0;
    double variance = 0.0;
    double standardDeviation = 0.0;
    double minTemperature = 100.0;
    double maxTemperature = -100.0;

    while (sampleCount < MAX_SAMPLES) {
        // Get the current temperature
        currentTemperature = rand() % 50 - 25; // Generate a random temperature between -25 and 25 degrees Celsius

        // Calculate the average temperature
        averageTemperature += currentTemperature;

        // Calculate the variance
        variance += pow(currentTemperature - averageTemperature, 2);

        // Update the minimum and maximum temperatures
        if (currentTemperature < minTemperature) {
            minTemperature = currentTemperature;
        }
        if (currentTemperature > maxTemperature) {
            maxTemperature = currentTemperature;
        }

        // Add the temperature sample to the array
        samples[sampleCount].temperature = currentTemperature;
        samples[sampleCount].timestamp = currentTime;
        sampleCount++;

        // Wait for the next sample interval
        sleep(SAMPLE_INTERVAL);
        currentTime = time(NULL);
    }

    // Calculate the standard deviation
    standardDeviation = sqrt(variance / sampleCount);

    // Print the results
    printf("Average temperature: %.2f\n", averageTemperature / sampleCount);
    printf("Standard deviation: %.2f\n", standardDeviation);
    printf("Minimum temperature: %.2f\n", minTemperature);
    printf("Maximum temperature: %.2f\n", maxTemperature);

    return 0;
}