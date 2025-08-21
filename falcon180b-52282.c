//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TEMP_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double temperature;
    time_t last_update_time;
} TemperatureSensor;

TemperatureSensor sensors[MAX_TEMP_SENSORS];
int num_sensors;

void init() {
    num_sensors = 0;
}

void add_sensor(char* name) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_update_time = 0;
    num_sensors++;
}

void update_sensor(int sensor_index, double temperature) {
    sensors[sensor_index].temperature = temperature;
    sensors[sensor_index].last_update_time = time(NULL);
}

void print_sensors() {
    printf("Sensor name\t\tTemperature\tLast update time\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%-20s\t%.2f\t\t%s\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_update_time));
    }
}

int main() {
    init();
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("HDD");
    add_sensor("RAM");
    add_sensor("PSU");
    add_sensor("Case");
    add_sensor("CPU fan");
    add_sensor("Case fan");
    add_sensor("CPU pump");
    add_sensor("Reservoir");

    while (true) {
        print_sensors();
        sleep(5);
    }

    return 0;
}