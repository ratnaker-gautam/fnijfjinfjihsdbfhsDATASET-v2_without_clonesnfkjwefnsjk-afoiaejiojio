//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor readings
#define TEMP_MIN 0
#define TEMP_MAX 100

// Define the temperature alarm thresholds
#define TEMP_LOW_ALARM 10
#define TEMP_HIGH_ALARM 90

// Define the temperature display format
#define TEMP_DISPLAY_FORMAT "%.1f"

// Define the temperature display units
#define TEMP_DISPLAY_UNITS "°C"

// Define the temperature display interval (in seconds)
#define TEMP_DISPLAY_INTERVAL 1

// Main program loop
int main(void) {
    // Initialize the temperature sensor
    srand(time(NULL));

    // Initialize the temperature display
    printf("Temperature Monitor\n");
    printf("-----------------\n");
    printf("Temperature: " TEMP_DISPLAY_FORMAT TEMP_DISPLAY_UNITS "\n", (double)rand() / RAND_MAX * (TEMP_MAX - TEMP_MIN) + TEMP_MIN);

    // Loop forever, displaying the temperature and checking for alarms
    while (1) {
        // Get the current temperature
        double temperature = (double)rand() / RAND_MAX * (TEMP_MAX - TEMP_MIN) + TEMP_MIN;

        // Display the temperature
        printf("Temperature: " TEMP_DISPLAY_FORMAT TEMP_DISPLAY_UNITS "\n", temperature);

        // Check for alarms
        if (temperature < TEMP_LOW_ALARM) {
            printf("Low temperature alarm!\n");
        } else if (temperature > TEMP_HIGH_ALARM) {
            printf("High temperature alarm!\n");
        }

        // Sleep for the temperature display interval
        sleep(TEMP_DISPLAY_INTERVAL);
    }

    return 0;
}