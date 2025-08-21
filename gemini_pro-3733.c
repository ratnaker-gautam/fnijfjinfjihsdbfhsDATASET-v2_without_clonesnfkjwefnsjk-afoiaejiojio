//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define MAX_TEMP 125  // Maximum temperature in Celsius
#define MIN_TEMP -55  // Minimum temperature in Celsius
#define TEMP_STEP 5   // Temperature step in Celsius

// Define the temperature sensor data structure
typedef struct {
    float temperature;  // Temperature in Celsius
    uint8_t status;     // Status of the sensor (0 = OK, 1 = Error)
} temperature_sensor_t;

// Initialize the temperature sensor
void init_temperature_sensor(temperature_sensor_t *sensor) {
    sensor->temperature = 25.0;  // Set the initial temperature to 25 degrees Celsius
    sensor->status = 0;        // Set the sensor status to OK
}

// Read the temperature from the sensor
float read_temperature(temperature_sensor_t *sensor) {
    // Simulate reading the temperature from the sensor
    if (sensor->status == 0) {
        // Generate a random temperature within the specified range
        sensor->temperature = (float)rand() / (float)RAND_MAX * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
    } else {
        // Return an error value if the sensor is not OK
        sensor->temperature = -127.0;
    }

    return sensor->temperature;
}

// Print the temperature to the console
void print_temperature(temperature_sensor_t *sensor) {
    printf("Temperature: %.1f degrees Celsius\n", sensor->temperature);
}

// Main program
int main() {
    // Initialize the temperature sensor
    temperature_sensor_t sensor;
    init_temperature_sensor(&sensor);

    // Read the temperature from the sensor
    float temperature = read_temperature(&sensor);

    // Print the temperature to the console
    print_temperature(&sensor);

    return 0;
}