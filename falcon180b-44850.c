//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10

typedef struct {
    char name[20];
    float temperature;
    time_t last_update;
} Sensor;

Sensor sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(const char *name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached.\n");
        return;
    }

    Sensor *sensor = &sensors[num_sensors];
    strcpy(sensor->name, name);
    sensor->temperature = 0.0;
    sensor->last_update = 0;

    num_sensors++;
}

void update_sensor_temperature(int index, float temperature) {
    Sensor *sensor = &sensors[index];

    if (temperature < -273.15) {
        printf("Error: Temperature cannot be below absolute zero.\n");
        return;
    }

    sensor->temperature = temperature;
    sensor->last_update = time(NULL);
}

void print_sensor_info(int index) {
    Sensor *sensor = &sensors[index];

    printf("Name: %s\n", sensor->name);
    printf("Temperature: %.2f°C\n", sensor->temperature);
    printf("Last updated: %s\n", ctime(&sensor->last_update));
}

void main() {
    add_sensor("CPU");
    add_sensor("GPU");

    float cpu_temperature = 50.0;
    float gpu_temperature = 60.0;

    update_sensor_temperature(0, cpu_temperature);
    update_sensor_temperature(1, gpu_temperature);

    while (1) {
        system("clear");

        printf("Temperature Monitor\n");
        printf("===================\n");

        for (int i = 0; i < num_sensors; i++) {
            print_sensor_info(i);
        }

        printf("\nPress any key to update temperatures...\n");
        getchar();

        float new_cpu_temperature = (rand() % 101) - 50;
        float new_gpu_temperature = (rand() % 101) - 50;

        update_sensor_temperature(0, new_cpu_temperature);
        update_sensor_temperature(1, new_gpu_temperature);

        sleep(1);
    }
}