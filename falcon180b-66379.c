//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define MIN_TEMP -273.15 // Celsius
#define MAX_TEMP 1000 // Celsius

typedef struct {
    time_t timestamp;
    double temperature;
} TemperatureReading;

TemperatureReading readings[MAX_TEMPERATURES];
int numReadings = 0;

void addReading(double temp) {
    if (numReadings >= MAX_TEMPERATURES) {
        printf("Error: Maximum number of readings reached.\n");
        return;
    }
    readings[numReadings].timestamp = time(NULL);
    readings[numReadings].temperature = temp;
    numReadings++;
}

void displayReadings() {
    printf("Temperature readings:\n");
    for (int i = 0; i < numReadings; i++) {
        printf("%ld: %.2f°C\n", readings[i].timestamp, readings[i].temperature);
    }
}

void calculateAverage() {
    if (numReadings == 0) {
        printf("No readings available.\n");
        return;
    }
    double sum = 0;
    for (int i = 0; i < numReadings; i++) {
        sum += readings[i].temperature;
    }
    double avg = sum / numReadings;
    printf("Average temperature: %.2f°C\n", avg);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        double temp = MIN_TEMP + (MAX_TEMP - MIN_TEMP) * rand() / RAND_MAX;
        addReading(temp);
        printf("Added reading: %.2f°C\n", temp);
    }
    displayReadings();
    calculateAverage();
    return 0;
}