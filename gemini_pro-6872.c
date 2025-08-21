//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 10

typedef struct {
    char name[32];
    float temperature;
    time_t last_update;
} sensor_t;

typedef struct {
    int num_sensors;
    sensor_t sensors[MAX_SENSORS];
} sensor_system_t;

sensor_system_t sensor_system;

void init_sensor_system() {
    sensor_system.num_sensors = 0;
}

void add_sensor(char *name) {
    if (sensor_system.num_sensors >= MAX_SENSORS) {
        return;
    }

    strcpy(sensor_system.sensors[sensor_system.num_sensors].name, name);
    sensor_system.sensors[sensor_system.num_sensors].temperature = 0.0;
    sensor_system.sensors[sensor_system.num_sensors].last_update = time(NULL);
    sensor_system.num_sensors++;
}

void update_sensor(char *name, float temperature) {
    for (int i = 0; i < sensor_system.num_sensors; i++) {
        if (strcmp(sensor_system.sensors[i].name, name) == 0) {
            sensor_system.sensors[i].temperature = temperature;
            sensor_system.sensors[i].last_update = time(NULL);
            return;
        }
    }
}

void print_sensor_system() {
    printf("Sensor System:\n");
    for (int i = 0; i < sensor_system.num_sensors; i++) {
        printf("  %s: %.2f°C (last updated %ld seconds ago)\n",
            sensor_system.sensors[i].name,
            sensor_system.sensors[i].temperature,
            time(NULL) - sensor_system.sensors[i].last_update);
    }
}

int main() {
    init_sensor_system();

    add_sensor("Living Room");
    add_sensor("Kitchen");
    add_sensor("Bedroom");

    update_sensor("Living Room", 22.5);
    update_sensor("Kitchen", 23.0);
    update_sensor("Bedroom", 21.0);

    print_sensor_system();

    return 0;
}