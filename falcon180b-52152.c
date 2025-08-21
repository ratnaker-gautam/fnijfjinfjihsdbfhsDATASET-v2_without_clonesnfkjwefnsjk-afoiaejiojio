//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 64
#define SENSOR_VALUE_LENGTH 16
#define SENSOR_VALUE_FORMAT "%.2f"

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    char value[SENSOR_VALUE_LENGTH];
    double temperature;
} Sensor;

Sensor sensors[MAX_SENSORS];
int sensorCount = 0;

void addSensor(const char* name) {
    if (sensorCount >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[sensorCount].name, name);
    sprintf(sensors[sensorCount].value, "N/A");
    sensors[sensorCount].temperature = 0;

    sensorCount++;
}

void updateSensor(int index, double temperature) {
    sensors[index].temperature = temperature;
    sprintf(sensors[index].value, SENSOR_VALUE_FORMAT, temperature);
}

void printSensors() {
    printf("Temperature Monitor\n");
    printf("--------------------\n");

    for (int i = 0; i < sensorCount; i++) {
        printf("%s : %s\n", sensors[i].name, sensors[i].value);
    }
}

int main() {
    addSensor("CPU");
    addSensor("GPU");

    while (1) {
        printSensors();

        sleep(5); // Update every 5 seconds
    }

    return 0;
}