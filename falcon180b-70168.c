//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME 20
#define MAX_DATA_POINTS 100

typedef struct {
    char name[MAX_SENSOR_NAME];
    double temperature[MAX_DATA_POINTS];
    int index;
} sensor_t;

sensor_t sensors[MAX_SENSORS] = {{0}};
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strncpy(sensors[num_sensors].name, name, MAX_SENSOR_NAME);
    sensors[num_sensors].index = 0;
    num_sensors++;
}

int get_sensor_index(char* name) {
    for (int i = 0; i < num_sensors; i++) {
        if (strcmp(sensors[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void record_temperature(int sensor_index, double temperature) {
    sensors[sensor_index].temperature[sensors[sensor_index].index++] = temperature;
}

void display_sensor_data(int sensor_index) {
    printf("Sensor %s:\n", sensors[sensor_index].name);
    printf("--------------------\n");
    for (int i = 0; i < sensors[sensor_index].index; i++) {
        printf("%f\n", sensors[sensor_index].temperature[i]);
    }
}

void display_all_sensor_data() {
    for (int i = 0; i < num_sensors; i++) {
        display_sensor_data(i);
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("RAM");

    record_temperature(0, 50.0);
    record_temperature(1, 60.0);
    record_temperature(2, 70.0);

    display_all_sensor_data();

    return 0;
}