//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_NAME_LENGTH 64
#define SENSOR_INTERVAL 5 // seconds

// Struct to represent a temperature sensor
typedef struct {
    char name[SENSOR_NAME_LENGTH];
    int temperature;
    time_t last_updated;
} TemperatureSensor;

// Function to initialize a temperature sensor
void init_sensor(TemperatureSensor* sensor, const char* name) {
    strcpy(sensor->name, name);
    sensor->temperature = 0;
    sensor->last_updated = 0;
}

// Function to update a temperature sensor's temperature
void update_sensor(TemperatureSensor* sensor, int temperature) {
    sensor->temperature = temperature;
    sensor->last_updated = time(NULL);
}

// Function to print the current temperature readings for all sensors
void print_sensors(TemperatureSensor sensors[], int num_sensors) {
    printf("Current temperature readings:\n");
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].last_updated > 0) {
            printf("%s: %d degrees Celsius (updated %ld seconds ago)\n", sensors[i].name, sensors[i].temperature, time(NULL) - sensors[i].last_updated);
        } else {
            printf("%s: N/A\n", sensors[i].name);
        }
    }
}

// Function to monitor temperature sensors and update their temperatures at regular intervals
void monitor_sensors(TemperatureSensor sensors[], int num_sensors) {
    while (1) {
        for (int i = 0; i < num_sensors; i++) {
            if (sensors[i].last_updated > 0 && time(NULL) - sensors[i].last_updated >= SENSOR_INTERVAL) {
                update_sensor(&sensors[i], rand() % 100);
            }
        }
        print_sensors(sensors, num_sensors);
        sleep(SENSOR_INTERVAL);
    }
}

int main() {
    TemperatureSensor sensors[MAX_SENSORS];

    // Initialize temperature sensors
    init_sensor(&sensors[0], "CPU");
    init_sensor(&sensors[1], "GPU");
    init_sensor(&sensors[2], "HDD");
    init_sensor(&sensors[3], "RAM");
    init_sensor(&sensors[4], "PSU");
    int num_sensors = 5;

    // Monitor temperature sensors
    monitor_sensors(sensors, num_sensors);

    return 0;
}