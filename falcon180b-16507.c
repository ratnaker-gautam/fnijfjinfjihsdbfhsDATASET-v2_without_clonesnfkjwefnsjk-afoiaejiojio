//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_ACTUATORS 10

typedef struct {
    char name[20];
    int value;
} Sensor;

typedef struct {
    char name[20];
    int value;
    int target;
} Actuator;

int numSensors = 0;
int numActuators = 0;
Sensor sensors[MAX_SENSORS];
Actuator actuators[MAX_ACTUATORS];

void addSensor(char* name, int value) {
    if (numSensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached\n");
        return;
    }
    strcpy(sensors[numSensors].name, name);
    sensors[numSensors].value = value;
    numSensors++;
}

void addActuator(char* name, int value, int target) {
    if (numActuators >= MAX_ACTUATORS) {
        printf("Error: Maximum number of actuators reached\n");
        return;
    }
    strcpy(actuators[numActuators].name, name);
    actuators[numActuators].value = value;
    actuators[numActuators].target = target;
    numActuators++;
}

void updateSensorValue(int index, int value) {
    sensors[index].value = value;
}

void updateActuatorValue(int index, int value) {
    actuators[index].value = value;
}

void updateActuatorTarget(int index, int target) {
    actuators[index].target = target;
}

void printSensors() {
    printf("Sensors:\n");
    for (int i = 0; i < numSensors; i++) {
        printf("%s: %d\n", sensors[i].name, sensors[i].value);
    }
}

void printActuators() {
    printf("\nActuators:\n");
    for (int i = 0; i < numActuators; i++) {
        printf("%s: %d (Target: %d)\n", actuators[i].name, actuators[i].value, actuators[i].target);
    }
}

int main() {
    addSensor("Temperature", 25);
    addSensor("Humidity", 50);
    addActuator("Fan", 0, 100);
    addActuator("AC", 0, 100);

    updateSensorValue(0, 26);
    updateActuatorValue(0, 50);
    updateActuatorTarget(0, 75);

    printSensors();
    printActuators();

    return 0;
}