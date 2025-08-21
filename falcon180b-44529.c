//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 4
#define SENSOR_DATA_INTERVAL_SECONDS 5
#define TEMP_THRESHOLD 30

typedef struct {
    char name[32];
    float temperature;
    float humidity;
} SensorData;

SensorData sensors[MAX_SENSORS];
int sensorCount = 0;

void initSensor(SensorData* sensor) {
    strcpy(sensor->name, "");
    sensor->temperature = 0;
    sensor->humidity = 0;
}

void addSensor(SensorData* sensor) {
    if (sensorCount >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    initSensor(sensor);
    strcpy(sensors[sensorCount++].name, sensor->name);
}

void removeSensor(char* name) {
    int i;
    for (i = 0; i < sensorCount; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            sensorCount--;
            break;
        }
    }
}

void updateSensorData(SensorData* sensor) {
    sensor->temperature = rand() % 50 + 20;
    sensor->humidity = rand() % 50 + 20;
}

void printSensorData() {
    printf("Sensor Data:\n");
    printf("--------------------\n");
    printf("Sensor Name | Temperature | Humidity\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < sensorCount; i++) {
        printf("%-32s | %.2f C | %.2f %%\n", sensors[i].name, sensors[i].temperature, sensors[i].humidity);
    }
}

int main() {
    srand(time(NULL));
    addSensor(&sensors[0]);
    addSensor(&sensors[1]);

    while (1) {
        printSensorData();
        sleep(SENSOR_DATA_INTERVAL_SECONDS);
    }

    return 0;
}