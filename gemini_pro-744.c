//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the sensor data structure
typedef struct {
    float temperature;
    time_t timestamp;
} sensor_data_t;

// Define the maximum number of sensor readings to store
#define MAX_READINGS 100

// Declare the global variables
sensor_data_t readings[MAX_READINGS];
int num_readings = 0;

// Function to add a new sensor reading to the array
void add_reading(float temperature) {
    // Check if the array is full
    if (num_readings >= MAX_READINGS) {
        // If the array is full, shift the readings down by one
        for (int i = 0; i < num_readings - 1; i++) {
            readings[i] = readings[i + 1];
        }
    }

    // Add the new reading to the end of the array
    readings[num_readings].temperature = temperature;
    readings[num_readings].timestamp = time(NULL);

    // Increment the number of readings
    num_readings++;
}

// Function to get the average temperature of the last n readings
float get_average_temperature(int n) {
    // Check if n is valid
    if (n > num_readings) {
        return -1;
    }

    // Calculate the average temperature
    float average_temperature = 0;
    for (int i = num_readings - n; i < num_readings; i++) {
        average_temperature += readings[i].temperature;
    }
    average_temperature /= n;

    // Return the average temperature
    return average_temperature;
}

// Function to get the maximum temperature of the last n readings
float get_max_temperature(int n) {
    // Check if n is valid
    if (n > num_readings) {
        return -1;
    }

    // Calculate the maximum temperature
    float max_temperature = -1;
    for (int i = num_readings - n; i < num_readings; i++) {
        if (readings[i].temperature > max_temperature) {
            max_temperature = readings[i].temperature;
        }
    }

    // Return the maximum temperature
    return max_temperature;
}

// Function to get the minimum temperature of the last n readings
float get_min_temperature(int n) {
    // Check if n is valid
    if (n > num_readings) {
        return -1;
    }

    // Calculate the minimum temperature
    float min_temperature = -1;
    for (int i = num_readings - n; i < num_readings; i++) {
        if (readings[i].temperature < min_temperature) {
            min_temperature = readings[i].temperature;
        }
    }

    // Return the minimum temperature
    return min_temperature;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate some random temperature readings
    for (int i = 0; i < MAX_READINGS; i++) {
        add_reading((float) (rand() % 100) / 10);
    }

    // Print the average, maximum, and minimum temperatures of the last 10 readings
    printf("Average temperature: %.1f\n", get_average_temperature(10));
    printf("Maximum temperature: %.1f\n", get_max_temperature(10));
    printf("Minimum temperature: %.1f\n", get_min_temperature(10));

    return 0;
}