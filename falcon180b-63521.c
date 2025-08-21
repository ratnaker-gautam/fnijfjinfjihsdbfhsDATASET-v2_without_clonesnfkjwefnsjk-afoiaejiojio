//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_ERROR -1
#define TEMP_SENSOR_DISCONNECTED -2

typedef struct {
    int id;
    char name[20];
    int connected;
    float temperature;
} TempSensor;

TempSensor sensors[MAX_TEMP_SENSORS];
int numSensors;

void initSensors() {
    numSensors = 0;
    for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
        sensors[i].id = i;
        sensors[i].connected = 0;
        sensors[i].temperature = TEMP_SENSOR_ERROR;
    }
}

void addSensor(int id, char* name) {
    if (numSensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    sensors[numSensors].id = id;
    strcpy(sensors[numSensors].name, name);
    sensors[numSensors].connected = 0;
    sensors[numSensors].temperature = TEMP_SENSOR_ERROR;

    numSensors++;
}

void removeSensor(int id) {
    for (int i = 0; i < numSensors; i++) {
        if (sensors[i].id == id) {
            sensors[i].connected = 0;
            sensors[i].temperature = TEMP_SENSOR_ERROR;
            break;
        }
    }
}

void updateSensors() {
    time_t now = time(NULL);
    for (int i = 0; i < numSensors; i++) {
        if (sensors[i].connected) {
            sensors[i].temperature = rand() % 100;
        } else {
            sensors[i].temperature = TEMP_SENSOR_DISCONNECTED;
        }
    }
}

void printSensors() {
    printf("ID\tName\tConnected\tTemperature\n");
    for (int i = 0; i < numSensors; i++) {
        if (sensors[i].connected) {
            printf("%d\t%s\tYes\t%.2f\n", sensors[i].id, sensors[i].name, sensors[i].temperature);
        } else {
            printf("%d\t%s\tNo\tDisconnected\n", sensors[i].id, sensors[i].name);
        }
    }
}

int main() {
    initSensors();
    addSensor(1, "Sensor 1");
    addSensor(2, "Sensor 2");
    addSensor(3, "Sensor 3");

    while (1) {
        updateSensors();
        printSensors();
        sleep(1);
    }

    return 0;
}