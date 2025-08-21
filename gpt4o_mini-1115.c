//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define TEMP_THRESHOLD 75.0
#define ALARM_THRESHOLD 85.0

typedef struct {
    int id;
    float temperature;
    char status[20];
} Sensor;

void initSensor(Sensor *sensor, int id) {
    sensor->id = id;
    sensor->temperature = 0.0;
    strcpy(sensor->status, "Normal");
}

void readTemperature(Sensor *sensor) {
    // Simulate reading temperature
    sensor->temperature = rand() % 100; // Random temperature between 0 and 99
}

void checkStatus(Sensor *sensor) {
    if (sensor->temperature > ALARM_THRESHOLD) {
        strcpy(sensor->status, "Critical");
    } else if (sensor->temperature > TEMP_THRESHOLD) {
        strcpy(sensor->status, "Warning");
    } else {
        strcpy(sensor->status, "Normal");
    }
}

void displaySensorData(Sensor *sensor) {
    printf("Sensor ID: %d || Temperature: %.2f °C || Status: %s\n", 
           sensor->id, sensor->temperature, sensor->status);
}

void logDataToFile(Sensor *sensor) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file) {
        fprintf(file, "Sensor ID: %d | Temperature: %.2f | Status: %s | Timestamp: %ld\n", 
                sensor->id, sensor->temperature, sensor->status, time(NULL));
        fclose(file);
    } else {
        perror("Failed to open log file");
    }
}

void monitorSensors(Sensor sensors[], int numSensors) {
    for (int i = 0; i < numSensors; i++) {
        readTemperature(&sensors[i]);
        checkStatus(&sensors[i]);
        displaySensorData(&sensors[i]);
        logDataToFile(&sensors[i]);
    }
}

int main() {
    srand(time(NULL));

    Sensor sensors[MAX_SENSORS];
    int numSensors = 5; // Simulating 5 sensors

    for (int i = 0; i < numSensors; i++) {
        initSensor(&sensors[i], i + 1);
    }

    while (1) {
        monitorSensors(sensors, numSensors);
        sleep(5); // Wait for 5 seconds before the next reading
    }

    return 0;
}