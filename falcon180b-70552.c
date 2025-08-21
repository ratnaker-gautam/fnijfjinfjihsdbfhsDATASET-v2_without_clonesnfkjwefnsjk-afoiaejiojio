//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_SENSOR_NAME_LENGTH 20
#define MAX_SENSOR_VALUE_LENGTH 20

// Sensor structure
typedef struct {
    char name[MAX_SENSOR_NAME_LENGTH];
    char value[MAX_SENSOR_VALUE_LENGTH];
    float temperature;
} sensor_t;

// Function to initialize a sensor
void init_sensor(sensor_t *sensor, char *name, char *value) {
    strcpy(sensor->name, name);
    strcpy(sensor->value, value);
    sensor->temperature = 0;
}

// Function to update a sensor's temperature
void update_sensor(sensor_t *sensor) {
    float temperature = (rand() % 100) / 100.0;
    sensor->temperature = temperature;
    sprintf(sensor->value, "%.2f C", temperature);
}

// Function to print sensor information
void print_sensor(sensor_t *sensor) {
    printf("Sensor Name: %s\n", sensor->name);
    printf("Sensor Value: %s\n", sensor->value);
    printf("Temperature: %.2f C\n\n", sensor->temperature);
}

// Function to print all sensors
void print_sensors(sensor_t sensors[], int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        print_sensor(&sensors[i]);
    }
}

// Main function
int main() {
    // Initialize sensors
    sensor_t sensors[MAX_SENSORS];
    init_sensor(&sensors[0], "Core", "CPU");
    init_sensor(&sensors[1], "GPU", "Graphics");
    init_sensor(&sensors[2], "RAM", "Memory");
    init_sensor(&sensors[3], "HDD", "Storage");
    init_sensor(&sensors[4], "Fan", "Cooling");
    init_sensor(&sensors[5], "PSU", "Power");
    init_sensor(&sensors[6], "Case", "Chassis");
    init_sensor(&sensors[7], "MB", "Motherboard");
    init_sensor(&sensors[8], "Net", "Network");
    init_sensor(&sensors[9], "Sys", "System");

    // Main loop
    while (1) {
        system("clear");
        print_sensors(sensors, MAX_SENSORS);
        sleep(5);
        for (int i = 0; i < MAX_SENSORS; i++) {
            update_sensor(&sensors[i]);
        }
    }

    return 0;
}