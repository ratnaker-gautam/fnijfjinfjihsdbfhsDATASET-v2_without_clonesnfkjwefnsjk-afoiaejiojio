//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>

#define MAX_SENSORS 10

typedef struct {
    char name[20];
    int id;
    float temperature;
    float threshold;
    int status;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void init_sensor(sensor_t *sensor) {
    strcpy(sensor->name, "Sensor");
    sensor->id = num_sensors++;
    sensor->temperature = 0;
    sensor->threshold = 0;
    sensor->status = 0;
}

int add_sensor() {
    if (num_sensors >= MAX_SENSORS) {
        printf("Maximum number of sensors reached.\n");
        return -1;
    }
    sensor_t *sensor = &sensors[num_sensors];
    init_sensor(sensor);
    return num_sensors - 1;
}

int set_threshold(int sensor_id, float threshold) {
    if (sensor_id < 0 || sensor_id >= num_sensors) {
        printf("Invalid sensor ID.\n");
        return -1;
    }
    sensors[sensor_id].threshold = threshold;
    return 0;
}

int get_sensor_status(int sensor_id) {
    if (sensor_id < 0 || sensor_id >= num_sensors) {
        printf("Invalid sensor ID.\n");
        return -1;
    }
    return sensors[sensor_id].status;
}

int main() {
    int i;

    // Initialize sensors
    for (i = 0; i < MAX_SENSORS; i++) {
        init_sensor(&sensors[i]);
    }

    // Add more sensors
    add_sensor();
    add_sensor();

    // Set thresholds
    set_threshold(0, 25.0);
    set_threshold(1, 30.0);

    // Simulate temperature changes
    while (1) {
        for (i = 0; i < num_sensors; i++) {
            sensors[i].temperature += 0.1;
            if (sensors[i].temperature >= sensors[i].threshold) {
                sensors[i].status = 1;
            } else {
                sensors[i].status = 0;
            }
        }
        sleep(1);
    }

    return 0;
}