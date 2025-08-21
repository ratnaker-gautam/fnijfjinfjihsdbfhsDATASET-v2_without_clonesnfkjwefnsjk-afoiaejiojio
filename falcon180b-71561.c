//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10
#define MAX_SENSOR_VALUE_DIGITS 6
#define MAX_SENSOR_VALUE_DECIMALS 3

#define SENSOR_NAME_LENGTH 20
#define SENSOR_VALUE_LENGTH 10
#define SENSOR_VALUE_DIGITS 6
#define SENSOR_VALUE_DECIMALS 3

#define SENSOR_INVALID -1
#define SENSOR_VALID 1

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    int value;
    int valid;
} Sensor;

int main() {
    // Initialize sensors
    Sensor sensors[MAX_SENSORS];
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].name[0] = '\0';
        sensors[i].value = 0;
        sensors[i].valid = SENSOR_INVALID;
    }

    // Example sensors
    strcpy(sensors[0].name, "CPU temperature");
    sensors[0].value = 50;
    sensors[0].valid = SENSOR_VALID;

    strcpy(sensors[1].name, "GPU temperature");
    sensors[1].value = 60;
    sensors[1].valid = SENSOR_VALID;

    strcpy(sensors[2].name, "Ambient temperature");
    sensors[2].value = 20;
    sensors[2].valid = SENSOR_VALID;

    // Example usage
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].valid == SENSOR_VALID) {
            printf("%s: %d.%03d °C\n", sensors[i].name, sensors[i].value / 100, abs(sensors[i].value) % 100);
        }
    }

    return 0;
}