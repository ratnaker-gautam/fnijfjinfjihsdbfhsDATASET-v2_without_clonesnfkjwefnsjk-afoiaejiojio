//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSOR_VALUE 100

// Sensor data structure
typedef struct {
    char name[20];
    int value;
} SensorData;

// Smart home data structure
typedef struct {
    int numSensors;
    SensorData sensors[MAX_SENSOR_VALUE];
} SmartHomeData;

// Function to initialize smart home data
void initSmartHomeData(SmartHomeData *data) {
    data->numSensors = 0;
}

// Function to add a sensor to the smart home data
void addSensor(SmartHomeData *data, char *name, int value) {
    if (data->numSensors >= MAX_SENSOR_VALUE) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(data->sensors[data->numSensors].name, name);
    data->sensors[data->numSensors].value = value;
    data->numSensors++;
}

// Function to print smart home data
void printSmartHomeData(SmartHomeData *data) {
    printf("Smart Home Data:\n");
    printf("-----------------\n");
    printf("Number of Sensors: %d\n", data->numSensors);
    for (int i = 0; i < data->numSensors; i++) {
        printf("Sensor Name: %s\n", data->sensors[i].name);
        printf("Sensor Value: %d\n", data->sensors[i].value);
    }
}

// Function to simulate sensor data
void simulateSensorData(SmartHomeData *data) {
    for (int i = 0; i < data->numSensors; i++) {
        data->sensors[i].value = rand() % MAX_SENSOR_VALUE;
    }
}

int main() {
    // Initialize smart home data
    SmartHomeData homeData;
    initSmartHomeData(&homeData);

    // Add sensors to smart home data
    addSensor(&homeData, "Temperature", 25);
    addSensor(&homeData, "Humidity", 60);

    // Print smart home data
    printSmartHomeData(&homeData);

    // Simulate sensor data
    simulateSensorData(&homeData);

    // Print smart home data
    printSmartHomeData(&homeData);

    return 0;
}