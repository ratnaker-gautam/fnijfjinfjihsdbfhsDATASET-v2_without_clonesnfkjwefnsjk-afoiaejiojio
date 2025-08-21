//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_TEMPERATURE_SENSORS 10
#define TEMP_SENSOR_NOT_FOUND -1

typedef struct {
    char name[50];
    float temperature;
} temperature_sensor_t;

temperature_sensor_t temperature_sensors[MAX_TEMPERATURE_SENSORS];
int num_temperature_sensors;

void initialize_temperature_sensors() {
    num_temperature_sensors = 0;
    for (int i = 0; i < MAX_TEMPERATURE_SENSORS; i++) {
        temperature_sensors[i].temperature = TEMP_SENSOR_NOT_FOUND;
    }
}

int add_temperature_sensor(char* name) {
    for (int i = 0; i < num_temperature_sensors; i++) {
        if (strcmp(temperature_sensors[i].name, name) == 0) {
            return i;
        }
    }
    if (num_temperature_sensors >= MAX_TEMPERATURE_SENSORS) {
        printf("Error: Maximum temperature sensors reached.\n");
        return TEMP_SENSOR_NOT_FOUND;
    }
    strcpy(temperature_sensors[num_temperature_sensors].name, name);
    temperature_sensors[num_temperature_sensors].temperature = TEMP_SENSOR_NOT_FOUND;
    num_temperature_sensors++;
    return num_temperature_sensors - 1;
}

int get_temperature(int sensor_id) {
    if (sensor_id >= 0 && sensor_id < num_temperature_sensors) {
        return temperature_sensors[sensor_id].temperature;
    } else {
        printf("Error: Invalid temperature sensor ID.\n");
        return TEMP_SENSOR_NOT_FOUND;
    }
}

void set_temperature(int sensor_id, float temperature) {
    if (sensor_id >= 0 && sensor_id < num_temperature_sensors) {
        temperature_sensors[sensor_id].temperature = temperature;
    } else {
        printf("Error: Invalid temperature sensor ID.\n");
    }
}

void print_temperature_sensors() {
    printf("Temperature sensors:\n");
    for (int i = 0; i < num_temperature_sensors; i++) {
        printf("%d. %s: %.2f\n", i+1, temperature_sensors[i].name, temperature_sensors[i].temperature);
    }
}

int main() {
    initialize_temperature_sensors();
    printf("Initialized temperature sensors.\n");
    int sensor_id = add_temperature_sensor("CPU temperature");
    printf("Added temperature sensor: CPU temperature\n");
    set_temperature(sensor_id, 50.0);
    printf("Set CPU temperature to 50.0\n");
    print_temperature_sensors();
    return 0;
}