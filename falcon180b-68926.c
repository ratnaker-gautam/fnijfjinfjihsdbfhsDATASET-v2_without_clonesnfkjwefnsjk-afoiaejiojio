//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TEMPERATURES 100
#define MIN_TEMPERATURE 0

// Define the structure for the temperature readings
typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureReading;

// Function to get the current time as a string
char* get_current_time() {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char buffer[26];
    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm);
    return strdup(buffer);
}

// Function to read the temperature from the sensor
float get_temperature() {
    // TODO: implement the code to read the temperature from the sensor
    return 0;
}

// Function to store the temperature reading in the array
void store_temperature_reading(TemperatureReading* readings, int index, float temperature) {
    readings[index].temperature = temperature;
    readings[index].timestamp = time(NULL);
}

// Function to display the temperature readings in a formatted manner
void display_temperature_readings(TemperatureReading* readings, int num_readings) {
    printf("Temperature readings:\n");
    for (int i = 0; i < num_readings; i++) {
        printf("%s: %.2f\n", readings[i].timestamp, readings[i].temperature);
    }
}

int main() {
    TemperatureReading readings[MAX_TEMPERATURES];
    int num_readings = 0;
    char* timestamp = get_current_time();

    // Initialize the temperature readings to the minimum temperature
    for (int i = 0; i < MAX_TEMPERATURES; i++) {
        readings[i].temperature = MIN_TEMPERATURE;
    }

    while (1) {
        // Get the current temperature reading
        float temperature = get_temperature();

        // Store the temperature reading in the array
        store_temperature_reading(readings, num_readings, temperature);

        // Increment the number of temperature readings
        num_readings++;

        // Check if the array is full
        if (num_readings == MAX_TEMPERATURES) {
            // If the array is full, overwrite the oldest reading
            for (int i = 0; i < MAX_TEMPERATURES - 1; i++) {
                readings[i] = readings[i + 1];
            }
            num_readings--;
        }

        // Display the temperature readings every 10 seconds
        if (num_readings % 10 == 0) {
            display_temperature_readings(readings, num_readings);
        }
    }

    return 0;
}