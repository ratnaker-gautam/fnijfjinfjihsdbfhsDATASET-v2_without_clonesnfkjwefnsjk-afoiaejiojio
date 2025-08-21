//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_SENSORS 10
#define TEMP_WARNING_THRESHOLD 75.0
#define MIN_TEMP 60.0
#define MAX_TEMP 100.0

typedef struct {
    int id;
    float temperature;
} TemperatureSensor;

void initializeSensors(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;  // Sensor IDs start from 1
        sensors[i].temperature = MIN_TEMP + (rand() % (int)(MAX_TEMP - MIN_TEMP + 1));
    }
}

void readTemperatures(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        // Simulating temperature change
        sensors[i].temperature += (float)(rand() % 5 - 2); // Change between -2 and +2
        if (sensors[i].temperature < MIN_TEMP) {
            sensors[i].temperature = MIN_TEMP;
        } else if (sensors[i].temperature > MAX_TEMP) {
            sensors[i].temperature = MAX_TEMP;
        }
    }
}

void displayTemperatures(TemperatureSensor sensors[], int count) {
    printf("\nCurrent Temperatures:\n");
    for (int i = 0; i < count; i++) {
        printf("Sensor %d: %.2f °F\n", sensors[i].id, sensors[i].temperature);
    }
}

void checkForWarnings(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > TEMP_WARNING_THRESHOLD) {
            printf("Warning: Sensor %d has exceeded the threshold! Current Temperature: %.2f °F\n",
                   sensors[i].id, sensors[i].temperature);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    TemperatureSensor sensors[MAX_SENSORS];
    int sensorCount = 5;

    initializeSensors(sensors, sensorCount);

    while (true) {
        readTemperatures(sensors, sensorCount);
        displayTemperatures(sensors, sensorCount);
        checkForWarnings(sensors, sensorCount);
        
        printf("\nMonitoring... Press Ctrl+C to exit.\n");
        sleep(5); // Wait for 5 seconds before next reading
    }

    return 0;
}