//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the temperature sensor readings
#define TEMP_MIN 0
#define TEMP_MAX 100

// Define the temperature warning thresholds
#define TEMP_WARN_LOW 10
#define TEMP_WARN_HIGH 90

// Define the temperature danger thresholds
#define TEMP_DANGER_LOW 0
#define TEMP_DANGER_HIGH 100

// Define the temperature display format
#define TEMP_DISPLAY_FORMAT "%d°C"

// Define the temperature display colors
#define TEMP_COLOR_NORMAL "\x1B[0m"
#define TEMP_COLOR_WARN "\x1B[33m"
#define TEMP_COLOR_DANGER "\x1B[31m"

// Generate a random temperature reading
int get_temperature() {
    return TEMP_MIN + (rand() % (TEMP_MAX - TEMP_MIN + 1));
}

// Display the temperature reading
void display_temperature(int temperature) {
    if (temperature < TEMP_WARN_LOW || temperature > TEMP_WARN_HIGH) {
        printf(TEMP_COLOR_WARN);
    } else if (temperature < TEMP_DANGER_LOW || temperature > TEMP_DANGER_HIGH) {
        printf(TEMP_COLOR_DANGER);
    } else {
        printf(TEMP_COLOR_NORMAL);
    }
    printf(TEMP_DISPLAY_FORMAT, temperature);
    printf(TEMP_COLOR_NORMAL);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Continuously monitor the temperature
    while (1) {
        // Get the temperature reading
        int temperature = get_temperature();

        // Display the temperature reading
        display_temperature(temperature);

        // Sleep for a second
        sleep(1);
    }

    return 0;
}