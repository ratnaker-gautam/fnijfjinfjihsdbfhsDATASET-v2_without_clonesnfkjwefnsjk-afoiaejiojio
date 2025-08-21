//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10

struct sensor {
    char name[32];
    float temperature;
    time_t last_updated;
};

void initialize_sensor(struct sensor *sensor, char *name) {
    strncpy(sensor->name, name, sizeof(sensor->name));
    sensor->temperature = 0;
    sensor->last_updated = 0;
}

void update_sensor_temperature(struct sensor *sensor, float temperature) {
    sensor->temperature = temperature;
    sensor->last_updated = time(NULL);
}

int main() {
    struct sensor sensors[MAX_SENSORS];
    int num_sensors = 0;

    initialize_sensor(&sensors[num_sensors], "CPU Core 1");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "CPU Core 2");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "CPU Core 3");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "CPU Core 4");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "GPU");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "Motherboard");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "Hard Drive");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "Power Supply");
    num_sensors++;
    initialize_sensor(&sensors[num_sensors], "Case");
    num_sensors++;

    while (1) {
        system("clear");
        printf("Medieval Temperature Monitor\n\n");

        for (int i = 0; i < num_sensors; i++) {
            if (sensors[i].last_updated > 0 && time(NULL) - sensors[i].last_updated <= 60) {
                printf("%s: %.2f°C (updated %ld seconds ago)\n", sensors[i].name, sensors[i].temperature, time(NULL) - sensors[i].last_updated);
            } else {
                printf("%s: N/A\n", sensors[i].name);
            }
        }

        sleep(5);
    }

    return 0;
}