//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 32

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    double temperature;
    time_t last_updated;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_updated = 0;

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

void update_sensor_temperature(int index, double temperature) {
    sensors[index].temperature = temperature;
    sensors[index].last_updated = time(NULL);
}

double get_sensor_temperature(int index) {
    if (index >= 0 && index < num_sensors) {
        return sensors[index].temperature;
    }

    return -1;
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f°C (last updated %s)\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_updated));
    }
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        print_sensors();
        sleep(5);
    }

    return 0;
}