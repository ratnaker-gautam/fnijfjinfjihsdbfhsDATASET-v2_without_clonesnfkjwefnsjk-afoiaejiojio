//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double temperature;
    time_t last_update;
} Sensor;

void init_sensor(Sensor* sensor, char* name) {
    strncpy(sensor->name, name, MAX_SENSOR_NAME_LENGTH);
    sensor->temperature = 0;
    sensor->last_update = 0;
}

void update_sensor(Sensor* sensor, double temperature) {
    sensor->temperature = temperature;
    sensor->last_update = time(NULL);
}

void print_sensor(Sensor* sensor) {
    printf("Sensor: %s\n", sensor->name);
    printf("Temperature: %.2f\n", sensor->temperature);
    printf("Last updated: %s\n", ctime(&sensor->last_update));
}

int main() {
    Sensor sensors[MAX_SENSORS];
    int num_sensors = 0;

    // Initialize sensors
    init_sensor(&sensors[num_sensors++], "CPU");
    init_sensor(&sensors[num_sensors++], "GPU");
    init_sensor(&sensors[num_sensors++], "Motherboard");
    init_sensor(&sensors[num_sensors++], "Hard Drive");
    init_sensor(&sensors[num_sensors++], "Memory");
    init_sensor(&sensors[num_sensors++], "Network");
    init_sensor(&sensors[num_sensors++], "Fan");
    init_sensor(&sensors[num_sensors++], "Power Supply");
    init_sensor(&sensors[num_sensors++], "Case");

    // Main loop
    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            double temperature = rand() % 100; // Simulate sensor readings
            update_sensor(&sensors[i], temperature);
        }

        printf("Current system temperatures:\n");
        for (int i = 0; i < num_sensors; i++) {
            print_sensor(&sensors[i]);
        }

        sleep(5); // Update every 5 seconds
    }

    return 0;
}