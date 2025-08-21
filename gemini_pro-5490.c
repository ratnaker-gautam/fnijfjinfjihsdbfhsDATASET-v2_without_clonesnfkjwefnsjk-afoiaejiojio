//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature range and the desired temperature.
#define MIN_TEMP 0
#define MAX_TEMP 100
#define DESIRED_TEMP 20

// Get a random temperature.
int get_temperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Monitor the temperature and take action if necessary.
void monitor_temperature() {
    int temperature;

    // Get the current temperature.
    temperature = get_temperature();

    // Print the current temperature.
    printf("Current temperature: %d\n", temperature);

    // Check if the temperature is too high or too low.
    if (temperature > DESIRED_TEMP) {
        printf("Temperature is too high!\n");
        // Take action to cool down the system.
    } else if (temperature < DESIRED_TEMP) {
        printf("Temperature is too low!\n");
        // Take action to warm up the system.
    } else {
        printf("Temperature is just right!\n");
    }
}

// Main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Monitor the temperature continuously.
    while (1) {
        monitor_temperature();
        // Sleep for 1 second.
        sleep(1);
    }

    return 0;
}