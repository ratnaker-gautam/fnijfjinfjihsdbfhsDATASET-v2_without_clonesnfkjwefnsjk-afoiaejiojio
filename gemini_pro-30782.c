//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize temperature sensor and set parameters
#define SENSOR_INIT() printf("Initializing temperature sensor...")
#define SENSOR_SET_RANGE(min, max) printf("Setting temperature range: %d - %d\n", min, max)
#define SENSOR_SET_PRECISION(precision) printf("Setting temperature precision: %d\n", precision)
#define SENSOR_SET_UPDATE_RATE(rate) printf("Setting temperature update rate: %d seconds\n", rate)

// Read temperature from sensor
#define SENSOR_READ() printf("Reading temperature from sensor...")

// Display temperature on console
#define CONSOLE_DISPLAY(temperature) printf("Current temperature: %d\n", temperature)

// Generate random temperature
int generate_random_temperature() {
    srand(time(NULL));
    return rand() % 100;
}

// Main program
int main() {
    // Initialize temperature sensor
    SENSOR_INIT();

    // Set temperature range
    SENSOR_SET_RANGE(-10, 50);

    // Set temperature precision
    SENSOR_SET_PRECISION(1);

    // Set temperature update rate
    SENSOR_SET_UPDATE_RATE(5);

    // Main loop
    while (1) {
        // Read temperature from sensor
        int temperature = generate_random_temperature();
        SENSOR_READ();

        // Display temperature on console
        CONSOLE_DISPLAY(temperature);

        // Sleep for update rate
        sleep(5);
    }

    return 0;
}