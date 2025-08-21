//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 16
#define SENSOR_NAME_LENGTH 16

struct sensor {
    char name[SENSOR_NAME_LENGTH];
    double temperature;
    time_t last_updated;
};

void init_sensor(struct sensor *sensor, const char *name) {
    strncpy(sensor->name, name, SENSOR_NAME_LENGTH);
    sensor->temperature = 0;
    sensor->last_updated = 0;
}

void update_sensor_temperature(struct sensor *sensor, double temperature) {
    sensor->temperature = temperature;
    sensor->last_updated = time(NULL);
}

double get_sensor_temperature(struct sensor *sensor) {
    return sensor->temperature;
}

time_t get_sensor_last_updated(struct sensor *sensor) {
    return sensor->last_updated;
}

int main() {
    struct sensor sensors[MAX_SENSORS];
    int num_sensors = 0;

    init_sensor(&sensors[num_sensors], "CPU");
    num_sensors++;

    init_sensor(&sensors[num_sensors], "GPU");
    num_sensors++;

    // Add more sensors here

    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            double temperature = get_sensor_temperature(&sensors[i]);
            time_t last_updated = get_sensor_last_updated(&sensors[i]);

            printf("Sensor %s: %.2f°C (last updated %s)\n", sensors[i].name, temperature, ctime(&last_updated));
        }

        sleep(5);
    }

    return 0;
}