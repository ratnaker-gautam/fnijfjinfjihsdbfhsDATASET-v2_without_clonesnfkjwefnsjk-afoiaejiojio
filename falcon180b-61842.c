//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_ACTUATORS 10

// Structure to represent sensor data
typedef struct {
    char name[20];
    int value;
} Sensor;

// Structure to represent actuator data
typedef struct {
    char name[20];
    int value;
} Actuator;

// Initialize the sensor and actuator arrays
Sensor sensors[MAX_SENSORS];
Actuator actuators[MAX_ACTUATORS];

int numSensors = 0;
int numActuators = 0;

// Function to add a sensor
void addSensor(char *name, int value) {
    if (numSensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[numSensors].name, name);
    sensors[numSensors].value = value;

    numSensors++;
}

// Function to add an actuator
void addActuator(char *name, int value) {
    if (numActuators >= MAX_ACTUATORS) {
        printf("Error: Maximum number of actuators reached.\n");
        return;
    }

    strcpy(actuators[numActuators].name, name);
    actuators[numActuators].value = value;

    numActuators++;
}

// Function to read sensor values
void readSensors() {
    for (int i = 0; i < numSensors; i++) {
        printf("Sensor %s: %d\n", sensors[i].name, sensors[i].value);
    }
}

// Function to set actuator values
void setActuators() {
    for (int i = 0; i < numActuators; i++) {
        printf("Actuator %s: %d\n", actuators[i].name, actuators[i].value);
    }
}

// Function to create a new automation rule
void createRule(char *sensorName, char *actuatorName, int threshold) {
    // TODO: Implement rule creation logic
}

// Function to execute automation rules
void executeRules() {
    // TODO: Implement rule execution logic
}

// Main function
int main() {
    // Add sensors and actuators
    addSensor("Temperature", 25);
    addSensor("Humidity", 60);
    addActuator("Fan", 0);
    addActuator("AC", 0);

    // Read sensor values
    readSensors();

    // Set actuator values
    setActuators();

    // Create automation rules
    createRule("Temperature", "Fan", 30);
    createRule("Humidity", "AC", 70);

    // Execute automation rules
    executeRules();

    return 0;
}