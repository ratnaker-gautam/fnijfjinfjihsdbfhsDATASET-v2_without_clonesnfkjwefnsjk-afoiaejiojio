//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_MEASUREMENTS 1000

typedef struct {
    char name[20];
    float temperature;
    time_t timestamp;
} Sensor;

Sensor sensors[MAX_SENSORS];
int numSensors = 0;

void addSensor(char* name) {
    if (numSensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[numSensors].name, name);
    sensors[numSensors].temperature = 0;
    numSensors++;
}

void removeSensor(int index) {
    if (index >= numSensors) {
        printf("Error: Sensor not found.\n");
        return;
    }

    numSensors--;
    for (int i = index; i < numSensors; i++) {
        strcpy(sensors[i].name, sensors[i+1].name);
        sensors[i].temperature = sensors[i+1].temperature;
        sensors[i].timestamp = sensors[i+1].timestamp;
    }
}

void updateSensor(int index, float temperature) {
    if (index >= numSensors) {
        printf("Error: Sensor not found.\n");
        return;
    }

    sensors[index].temperature = temperature;
    sensors[index].timestamp = time(NULL);
}

void displaySensors() {
    printf("Name\tTemperature\tTimestamp\n");
    for (int i = 0; i < numSensors; i++) {
        printf("%s\t%.2f\t%s\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].timestamp));
    }
}

void main() {
    addSensor("CPU");
    addSensor("GPU");
    addSensor("HDD");

    while (1) {
        updateSensor(0, 40.5);
        updateSensor(1, 60.0);
        updateSensor(2, 25.7);

        displaySensors();
        sleep(5);
    }
}