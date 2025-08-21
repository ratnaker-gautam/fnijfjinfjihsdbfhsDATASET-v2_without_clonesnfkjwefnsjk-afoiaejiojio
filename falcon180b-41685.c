//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20

typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    double temperature;
    time_t last_updated;
} temperature_sensor_t;

temperature_sensor_t sensors[MAX_SENSORS];

int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_SENSORS) {
        printf("Error: Maximum number of sensors reached\n");
        return;
    }
    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = 0.0;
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

void print_sensor_info(int index) {
    printf("Sensor Name: %s\n", sensors[index].name);
    printf("Temperature: %.2f\n", sensors[index].temperature);
    printf("Last Updated: %s\n", ctime(&sensors[index].last_updated));
}

int main() {
    add_sensor("CPU");
    add_sensor("GPU");
    add_sensor("HDD");

    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            update_sensor_temperature(i, rand() % 100);
        }
        sleep(5);
    }

    return 0;
}