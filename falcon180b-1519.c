//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_DATA_POINTS 100

typedef struct {
    char name[20];
    int value;
} Sensor;

typedef struct {
    Sensor sensors[MAX_SENSORS];
    int numSensors;
    int numDataPoints;
    int dataPoints[MAX_DATA_POINTS];
} TemperatureMonitor;

void initTemperatureMonitor(TemperatureMonitor *monitor) {
    monitor->numSensors = 0;
    monitor->numDataPoints = 0;
}

int addSensor(TemperatureMonitor *monitor, char *name) {
    int i;
    for (i = 0; i < monitor->numSensors; i++) {
        if (strcmp(monitor->sensors[i].name, name) == 0) {
            return -1;
        }
    }
    if (monitor->numSensors >= MAX_SENSORS) {
        return -1;
    }
    strcpy(monitor->sensors[monitor->numSensors].name, name);
    monitor->numSensors++;
    return 0;
}

int addDataPoint(TemperatureMonitor *monitor, int sensorIndex, int value) {
    if (sensorIndex < 0 || sensorIndex >= monitor->numSensors) {
        return -1;
    }
    if (monitor->numDataPoints >= MAX_DATA_POINTS) {
        return -1;
    }
    monitor->sensors[sensorIndex].value = value;
    monitor->dataPoints[monitor->numDataPoints++] = value;
    return 0;
}

int getDataPoint(TemperatureMonitor *monitor, int index) {
    if (index < 0 || index >= monitor->numDataPoints) {
        return -1;
    }
    return monitor->dataPoints[index];
}

int printDataPoints(TemperatureMonitor *monitor) {
    int i;
    for (i = 0; i < monitor->numDataPoints; i++) {
        printf("%s: %d\n", monitor->sensors[i].name, monitor->dataPoints[i]);
    }
    return 0;
}

int main() {
    TemperatureMonitor monitor;
    initTemperatureMonitor(&monitor);
    addSensor(&monitor, "CPU");
    addSensor(&monitor, "GPU");
    addDataPoint(&monitor, 0, 60);
    addDataPoint(&monitor, 1, 70);
    printDataPoints(&monitor);
    return 0;
}