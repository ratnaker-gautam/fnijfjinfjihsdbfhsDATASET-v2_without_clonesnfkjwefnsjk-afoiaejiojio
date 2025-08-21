//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMPERATURE_SAMPLES 1000
#define TEMPERATURE_SAMPLE_INTERVAL_SECONDS 5

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureSample;

int main() {
    int i;
    char inputBuffer[100];
    double currentTemperature;
    TemperatureSample temperatureSamples[MAX_TEMPERATURE_SAMPLES];
    time_t startTime = time(NULL);
    time_t currentTime;
    FILE *temperatureFile;

    // Initialize temperature samples
    for (i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
        temperatureSamples[i].temperature = 0;
        temperatureSamples[i].timestamp = 0;
    }

    // Open temperature file for writing
    temperatureFile = fopen("temperature.txt", "w");
    if (temperatureFile == NULL) {
        printf("Error: Failed to open temperature file.\n");
        return 1;
    }

    // Prompt user for temperature input
    while (1) {
        printf("Enter current temperature (in Celsius): ");
        fgets(inputBuffer, sizeof(inputBuffer), stdin);
        sscanf(inputBuffer, "%lf", &currentTemperature);

        // Convert temperature to Kelvin
        currentTemperature += 273.15;

        // Add temperature sample to array
        if (i >= MAX_TEMPERATURE_SAMPLES) {
            printf("Temperature sample buffer is full.\n");
        } else {
            temperatureSamples[i].temperature = currentTemperature;
            temperatureSamples[i].timestamp = startTime + i * TEMPERATURE_SAMPLE_INTERVAL_SECONDS;
            i++;
        }

        // Write temperature sample to file
        fprintf(temperatureFile, "%.2lf,%.0lf\n", currentTemperature, temperatureSamples[i-1].timestamp);

        // Wait for next temperature sample interval
        currentTime = time(NULL);
        if (currentTime - startTime >= TEMPERATURE_SAMPLE_INTERVAL_SECONDS) {
            startTime = currentTime;
        }
    }

    // Close temperature file
    fclose(temperatureFile);

    return 0;
}