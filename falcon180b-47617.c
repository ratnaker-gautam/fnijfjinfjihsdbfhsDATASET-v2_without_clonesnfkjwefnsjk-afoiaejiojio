//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_NAME_LENGTH 20
#define TEMP_SENSOR_VALUE_LENGTH 10

typedef struct {
    char name[TEMP_SENSOR_NAME_LENGTH];
    char value[TEMP_SENSOR_VALUE_LENGTH];
} TempSensor;

TempSensor tempSensors[MAX_TEMP_SENSORS];
int numTempSensors;

void addTempSensor(char* name, char* value) {
    if (numTempSensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of temperature sensors reached.\n");
        exit(1);
    }

    strcpy(tempSensors[numTempSensors].name, name);
    strcpy(tempSensors[numTempSensors].value, value);

    numTempSensors++;
}

void printTempSensors() {
    printf("Temperature Sensors:\n");

    for (int i = 0; i < numTempSensors; i++) {
        printf("%s: %s\n", tempSensors[i].name, tempSensors[i].value);
    }
}

int main() {
    numTempSensors = 0;

    addTempSensor("CPU", "50°C");
    addTempSensor("GPU", "60°C");
    addTempSensor("Motherboard", "40°C");

    while (1) {
        printTempSensors();
        sleep(5); // Update every 5 seconds
    }

    return 0;
}