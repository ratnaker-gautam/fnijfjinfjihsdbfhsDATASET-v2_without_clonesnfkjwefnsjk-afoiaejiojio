//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_SIZE 20

struct sensor {
    char name[SENSOR_NAME_SIZE];
    int id;
    float temperature;
};

struct sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(const char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strncpy(sensors[num_sensors].name, name, SENSOR_NAME_SIZE);
    sensors[num_sensors].id = num_sensors + 1;
    num_sensors++;
}

void update_sensor_temperature(int sensor_id, float temperature) {
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].id == sensor_id) {
            sensors[i].temperature = temperature;
            break;
        }
    }
}

void print_sensor_list() {
    printf("Sensor List:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%d: %s - %.2f°C\n", i + 1, sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        print_sensor_list();
        sleep(5);
    }

    return 0;
}