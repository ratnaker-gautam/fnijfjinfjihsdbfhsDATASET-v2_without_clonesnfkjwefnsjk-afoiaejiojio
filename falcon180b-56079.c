//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME 20

typedef struct {
    char name[MAX_SENSOR_NAME];
    double temperature;
    time_t last_updated;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_updated = 0;

    num_sensors++;
}

void update_sensor(int index, double temperature) {
    if (index >= num_sensors) {
        printf("Error: Invalid sensor index\n");
        return;
    }

    sensors[index].temperature = temperature;
    sensors[index].last_updated = time(NULL);
}

void print_sensors() {
    printf("Sensors:\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("  %s: %.2f°C (last updated: %s)\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_updated));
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