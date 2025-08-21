//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 10
#define MAX_SENSOR_DATA_LENGTH 100

struct sensor {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
    char data[MAX_SENSOR_DATA_LENGTH];
};

int num_sensors = 0;
struct sensor sensors[MAX_SENSORS];

void add_sensor(char* name, char* value) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    strcpy(sensors[num_sensors].value, value);
    num_sensors++;
}

void monitor_sensors() {
    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            printf("Sensor %d: %s = %s\n", i, sensors[i].name, sensors[i].value);
        }

        sleep(5);
    }
}

int main() {
    add_sensor("CPU", "55");
    add_sensor("RAM", "80");
    add_sensor("HDD", "60");

    monitor_sensors();

    return 0;
}