//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENSORS 10
#define BUFFER_SIZE 1000

// Struct for sensor data
typedef struct {
    char name[20];
    float temperature;
    float humidity;
} sensor_t;

// Function prototypes
void read_sensors(sensor_t sensors[], int num_sensors);
void print_sensor_data(sensor_t sensor);

int main() {
    // Initialize sensor data
    sensor_t sensors[MAX_SENSORS];
    int num_sensors = 0;

    // Add some example sensors
    strcpy(sensors[num_sensors].name, "Living Room");
    sensors[num_sensors].temperature = 22.5;
    sensors[num_sensors].humidity = 50.0;
    num_sensors++;

    strcpy(sensors[num_sensors].name, "Bedroom");
    sensors[num_sensors].temperature = 20.0;
    sensors[num_sensors].humidity = 60.0;
    num_sensors++;

    // Read sensor data
    read_sensors(sensors, num_sensors);

    // Print sensor data
    printf("Sensor Data:\n");
    for (int i = 0; i < num_sensors; i++) {
        print_sensor_data(sensors[i]);
    }

    return 0;
}

// Reads sensor data and updates sensor structs
void read_sensors(sensor_t sensors[], int num_sensors) {
    // TODO: Implement sensor reading code here
}

// Prints the data for a single sensor
void print_sensor_data(sensor_t sensor) {
    printf("Name: %s\n", sensor.name);
    printf("Temperature: %.2f C\n", sensor.temperature);
    printf("Humidity: %.2f %%\n\n", sensor.humidity);
}