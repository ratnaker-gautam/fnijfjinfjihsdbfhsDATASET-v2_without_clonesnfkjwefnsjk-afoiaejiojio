//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// Define the temperature sensor readings
#define TEMP_SENSOR_READINGS 10

// Define the temperature sensor data structure
typedef struct {
    float temperature;
    time_t timestamp;
} temp_sensor_data;

// Define the temperature monitor data structure
typedef struct {
    temp_sensor_data readings[TEMP_SENSOR_READINGS];
    float average_temperature;
    float min_temperature;
    float max_temperature;
} temp_monitor_data;

// Initialize the temperature monitor data
temp_monitor_data temp_monitor = {
    .average_temperature = 0.0,
    .min_temperature = 0.0,
    .max_temperature = 0.0
};

// Get the temperature sensor readings
void get_temp_sensor_readings(temp_sensor_data *readings) {
    // Simulate temperature sensor readings
    for (int i = 0; i < TEMP_SENSOR_READINGS; i++) {
        readings[i].temperature = 20.0 + (float)rand() / (float)RAND_MAX * 10.0;
        readings[i].timestamp = time(NULL);
    }
}

// Update the temperature monitor data
void update_temp_monitor_data(temp_monitor_data *temp_monitor, temp_sensor_data *readings) {
    // Calculate the average temperature
    float average_temperature = 0.0;
    for (int i = 0; i < TEMP_SENSOR_READINGS; i++) {
        average_temperature += readings[i].temperature;
    }
    average_temperature /= TEMP_SENSOR_READINGS;

    // Calculate the minimum temperature
    float min_temperature = readings[0].temperature;
    for (int i = 1; i < TEMP_SENSOR_READINGS; i++) {
        if (readings[i].temperature < min_temperature) {
            min_temperature = readings[i].temperature;
        }
    }

    // Calculate the maximum temperature
    float max_temperature = readings[0].temperature;
    for (int i = 1; i < TEMP_SENSOR_READINGS; i++) {
        if (readings[i].temperature > max_temperature) {
            max_temperature = readings[i].temperature;
        }
    }

    // Update the temperature monitor data
    temp_monitor->average_temperature = average_temperature;
    temp_monitor->min_temperature = min_temperature;
    temp_monitor->max_temperature = max_temperature;
}

// Print the temperature monitor data
void print_temp_monitor_data(temp_monitor_data *temp_monitor) {
    printf("Average temperature: %.2f degrees Celsius\n", temp_monitor->average_temperature);
    printf("Minimum temperature: %.2f degrees Celsius\n", temp_monitor->min_temperature);
    printf("Maximum temperature: %.2f degrees Celsius\n", temp_monitor->max_temperature);
}

int main() {
    // Get the temperature sensor readings
    temp_sensor_data temp_sensor_readings[TEMP_SENSOR_READINGS];
    get_temp_sensor_readings(temp_sensor_readings);

    // Update the temperature monitor data
    update_temp_monitor_data(&temp_monitor, temp_sensor_readings);

    // Print the temperature monitor data
    print_temp_monitor_data(&temp_monitor);

    return 0;
}