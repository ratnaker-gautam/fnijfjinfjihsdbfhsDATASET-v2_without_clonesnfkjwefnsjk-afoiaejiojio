//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE_SAMPLES 100

// Struct to hold temperature data
typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureData;

// Function prototypes
void readTemperature(TemperatureData *data);
void printTemperatureHistory(TemperatureData *data, int numSamples);

int main() {
    TemperatureData temperatureData[MAX_TEMPERATURE_SAMPLES];
    int numSamples = 0;

    // Initialize random seed
    srand(time(NULL));

    // Read temperature and add to history
    while (numSamples < MAX_TEMPERATURE_SAMPLES) {
        readTemperature(&temperatureData[numSamples]);
        numSamples++;
    }

    // Print temperature history
    printf("Temperature history:\n");
    printTemperatureHistory(temperatureData, numSamples);

    return 0;
}

// Read temperature from sensor and add to history
void readTemperature(TemperatureData *data) {
    float temperature = rand() % 100; // Simulate random temperature readings
    data->temperature = temperature;
    data->timestamp = time(NULL);
}

// Print temperature history
void printTemperatureHistory(TemperatureData *data, int numSamples) {
    printf("Sample # | Temperature (C) | Timestamp\n");
    for (int i = 0; i < numSamples; i++) {
        struct tm *timestamp = localtime(&data[i].timestamp);
        printf("%d | %.2f | %s", i + 1, data[i].temperature, asctime(timestamp));
    }
}