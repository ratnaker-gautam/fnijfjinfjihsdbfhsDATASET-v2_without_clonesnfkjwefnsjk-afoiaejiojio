//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor's resolution
#define TEMP_RESOLUTION 0.1

// Define the temperature sensor's maximum and minimum values
#define TEMP_MAX 100.0
#define TEMP_MIN 0.0

// Define the temperature sensor's update interval (in seconds)
#define TEMP_UPDATE_INTERVAL 1

// Define the temperature monitor's alarm threshold (in degrees Celsius)
#define TEMP_ALARM_THRESHOLD 30.0

// Create a function to simulate the temperature sensor
double get_temperature() {
    // Generate a random temperature value within the specified range
    double temperature = TEMP_MIN + (double)rand() / RAND_MAX * (TEMP_MAX - TEMP_MIN);

    // Round the temperature value to the nearest 0.1 degree Celsius
    temperature = round(temperature / TEMP_RESOLUTION) * TEMP_RESOLUTION;

    return temperature;
}

// Create a function to monitor the temperature and raise an alarm if necessary
void monitor_temperature() {
    // Get the current temperature from the sensor
    double temperature = get_temperature();

    // Print the current temperature to the console
    printf("Current temperature: %.1f degrees Celsius\n", temperature);

    // Check if the temperature has exceeded the alarm threshold
    if (temperature >= TEMP_ALARM_THRESHOLD) {
        // Raise an alarm
        printf("*** WARNING: Temperature has exceeded the alarm threshold of %.1f degrees Celsius ***\n", TEMP_ALARM_THRESHOLD);
    }
}

// Create a function to run the temperature monitor in a loop
void run_temperature_monitor() {
    // Initialize the random number generator
    srand(time(NULL));

    // Run the temperature monitor indefinitely
    while (1) {
        // Monitor the temperature and raise an alarm if necessary
        monitor_temperature();

        // Sleep for the specified update interval
        sleep(TEMP_UPDATE_INTERVAL);
    }
}

// Create a main function to start the temperature monitor
int main() {
    // Run the temperature monitor in a loop
    run_temperature_monitor();

    return 0;
}