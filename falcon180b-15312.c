//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 8
#define SENSOR_NAME_LENGTH 32

typedef struct {
    char name[SENSOR_NAME_LENGTH];
    float temperature;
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

void update_sensor_temperature(int index, float temperature) {
    sensors[index].temperature = temperature;
    sensors[index].last_updated = time(NULL);
}

void print_sensor_info(int index) {
    printf("Name: %s\n", sensors[index].name);
    printf("Temperature: %.2f\n", sensors[index].temperature);
    printf("Last updated: %s\n", ctime(&sensors[index].last_updated));
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            update_sensor_temperature(i, rand() % 101);
        }

        printf("Current temperatures:\n");
        for (int i = 0; i < num_sensors; i++) {
            print_sensor_info(i);
        }

        sleep(5);
    }

    return 0;
}