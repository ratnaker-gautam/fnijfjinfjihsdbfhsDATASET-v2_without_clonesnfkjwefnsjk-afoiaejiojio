//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMPERATURES 100000
#define MAX_TEMPERATURE_NAME_LENGTH 20

typedef struct {
    double value;
    time_t timestamp;
    char name[MAX_TEMPERATURE_NAME_LENGTH];
} TemperatureReading;

TemperatureReading temperatureReadings[MAX_TEMPERATURES];

int temperatureReadingCount = 0;

void addTemperatureReading(double value, const char* name) {
    TemperatureReading reading;
    reading.value = value;
    reading.timestamp = time(NULL);
    strncpy(reading.name, name, MAX_TEMPERATURE_NAME_LENGTH);
    temperatureReadings[temperatureReadingCount++] = reading;
}

void printTemperatureReadings() {
    printf("Temperature Readings:\n");
    for (int i = 0; i < temperatureReadingCount; i++) {
        printf("%s: %.2fC at %s\n", temperatureReadings[i].name, temperatureReadings[i].value, ctime(&temperatureReadings[i].timestamp));
    }
}

void calculateAverageTemperature(double* average) {
    double sum = 0.0;
    int count = 0;
    for (int i = 0; i < temperatureReadingCount; i++) {
        sum += temperatureReadings[i].value;
        count++;
    }
    *average = sum / count;
}

int main() {
    double average;
    addTemperatureReading(25.0, "Room 1");
    addTemperatureReading(27.5, "Room 2");
    addTemperatureReading(30.0, "Room 3");
    addTemperatureReading(22.5, "Room 4");
    addTemperatureReading(28.0, "Room 5");
    calculateAverageTemperature(&average);
    printf("Average temperature: %.2fC\n", average);
    printTemperatureReadings();
    return 0;
}