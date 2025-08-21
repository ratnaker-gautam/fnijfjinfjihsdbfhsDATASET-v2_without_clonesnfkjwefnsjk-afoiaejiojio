//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of sensors the program can handle
#define MAX_SENSORS 10

// Define the structure for each sensor
typedef struct {
    char name[20];
    float temperature;
} Sensor;

// Function to initialize a sensor
void init_sensor(Sensor *sensor, char *name) {
    strcpy(sensor->name, name);
    sensor->temperature = 0.0;
}

// Function to update the temperature of a sensor
void update_sensor(Sensor *sensor, float new_temperature) {
    sensor->temperature = new_temperature;
}

// Function to print the current temperature of a sensor
void print_sensor(Sensor *sensor) {
    printf("%s: %.2f\n", sensor->name, sensor->temperature);
}

// Function to print the summary of all sensors
void print_summary(Sensor sensors[], int num_sensors) {
    printf("Temperature summary:\n");
    for (int i = 0; i < num_sensors; i++) {
        print_sensor(&sensors[i]);
    }
}

int main() {
    // Initialize the sensors
    Sensor sensors[MAX_SENSORS];
    for (int i = 0; i < MAX_SENSORS; i++) {
        init_sensor(&sensors[i], "Sensor ");
    }

    // Start monitoring the temperature
    while (1) {
        // Update the temperature of each sensor
        for (int i = 0; i < MAX_SENSORS; i++) {
            update_sensor(&sensors[i], rand() % 100);
        }

        // Print the summary of all sensors
        print_summary(sensors, MAX_SENSORS);

        // Wait for 1 second before updating again
        sleep(1);
    }

    return 0;
}