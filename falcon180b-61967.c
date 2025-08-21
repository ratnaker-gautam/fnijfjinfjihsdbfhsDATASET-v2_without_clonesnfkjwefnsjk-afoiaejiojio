//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_TEMPERATURE_SAMPLES 1000
#define TEMPERATURE_SAMPLE_FREQUENCY_MS 1000

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureSample;

int main() {
    TemperatureSample temperatureSamples[MAX_TEMPERATURE_SAMPLES];
    int temperatureSampleIndex = 0;
    double averageTemperature = 0.0;
    double minTemperature = 1000.0;
    double maxTemperature = -1000.0;
    double currentTemperature = 0.0;
    time_t startTime = time(NULL);
    int elapsedSeconds = 0;
    int numSamples = 0;

    while (elapsedSeconds < 60) {
        currentTemperature = rand() % 100;
        temperatureSamples[temperatureSampleIndex].temperature = currentTemperature;
        temperatureSamples[temperatureSampleIndex].timestamp = time(NULL);
        temperatureSampleIndex++;
        if (temperatureSampleIndex >= MAX_TEMPERATURE_SAMPLES) {
            temperatureSampleIndex = 0;
        }
        numSamples++;
        elapsedSeconds = (int)difftime(time(NULL), startTime);
    }

    printf("Temperature samples collected over %d seconds:\n", elapsedSeconds);
    printf("Minimum temperature: %.2f\n", minTemperature);
    printf("Maximum temperature: %.2f\n", maxTemperature);
    printf("Average temperature: %.2f\n", averageTemperature);
    printf("Number of samples: %d\n", numSamples);

    for (int i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
        TemperatureSample sample = temperatureSamples[i];
        printf("Sample %d: Temperature = %.2f, Timestamp = %ld\n", i, sample.temperature, sample.timestamp);
    }

    return 0;
}