//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TEMP_SENSORS 10
#define MAX_SENSOR_NAME_LEN 20

typedef struct {
    char name[MAX_SENSOR_NAME_LEN];
    double temperature;
    time_t last_update;
} TemperatureSensor;

TemperatureSensor sensors[MAX_TEMP_SENSORS];
int num_sensors = 0;

void add_sensor(char* name) {
    if (num_sensors >= MAX_TEMP_SENSORS) {
        printf("Error: Maximum number of sensors reached\n");
        return;
    }

    strncpy(sensors[num_sensors].name, name, MAX_SENSOR_NAME_LEN);
    sensors[num_sensors].temperature = 0;
    sensors[num_sensors].last_update = time(NULL);

    num_sensors++;
}

void update_sensor(int index, double temp) {
    sensors[index].temperature = temp;
    sensors[index].last_update = time(NULL);
}

void print_sensors() {
    printf("Temperature sensors:\n");

    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f°C (updated %s)\n", sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_update));
    }
}

void main() {
    add_sensor("CPU");
    add_sensor("GPU");

    while (1) {
        print_sensors();
        sleep(5); // Update temperature every 5 seconds
    }
}