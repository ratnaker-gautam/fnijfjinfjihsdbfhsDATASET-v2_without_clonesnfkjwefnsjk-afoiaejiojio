//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define TEMPERATURE_INTERVAL_MS 1000

typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureReading;

TemperatureReading readings[MAX_TEMPERATURES];
int numReadings = 0;

void addTemperatureReading(double temperature) {
    if (numReadings >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of readings reached.\n");
        return;
    }

    readings[numReadings].temperature = temperature;
    readings[numReadings].timestamp = time(NULL);

    numReadings++;
}

void displayTemperatureHistory() {
    printf("Temperature history:\n");
    for (int i = 0; i < numReadings; i++) {
        TemperatureReading reading = readings[i];
        double temperature = reading.temperature;
        time_t timestamp = reading.timestamp;

        struct tm *timeinfo = localtime(&timestamp);
        char timestampStr[64];
        strftime(timestampStr, sizeof(timestampStr), "%Y-%m-%d %H:%M:%S", timeinfo);

        printf("%.2f°C at %s\n", temperature, timestampStr);
    }
}

int main() {
    srand(time(NULL));

    addTemperatureReading(25.0);
    addTemperatureReading(27.5);
    addTemperatureReading(30.0);

    displayTemperatureHistory();

    while (1) {
        double newTemperature = rand() % 50 + 10;
        addTemperatureReading(newTemperature);

        sleep(TEMPERATURE_INTERVAL_MS / 1000);

        displayTemperatureHistory();
    }

    return 0;
}