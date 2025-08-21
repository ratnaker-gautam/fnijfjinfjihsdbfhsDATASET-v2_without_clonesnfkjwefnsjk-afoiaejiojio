//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
} Sensor;

int numSensors = 0;
Sensor sensors[MAX_SENSORS];

void addSensor(char *name, char *value) {
    if (numSensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[numSensors].name, name);
    strcpy(sensors[numSensors].value, value);

    numSensors++;
}

void printSensors() {
    printf("Sensors:\n");
    for (int i = 0; i < numSensors; i++) {
        printf("Name: %s, Value: %s\n", sensors[i].name, sensors[i].value);
    }
}

void processCommand(char *command) {
    char *name = strtok(command, " ");
    char *value = strtok(NULL, " ");

    if (name == NULL || value == NULL) {
        printf("Error: Invalid command format.\n");
        return;
    }

    addSensor(name, value);
}

int main() {
    addSensor("Temperature", "23.5");
    addSensor("Humidity", "45.2");

    printSensors();

    return 0;
}