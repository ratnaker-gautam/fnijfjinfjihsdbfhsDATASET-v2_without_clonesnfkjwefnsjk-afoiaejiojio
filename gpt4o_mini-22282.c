//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define TEMP_THRESHOLD 25.0
#define SAMPLING_INTERVAL 5

// Function to simulate reading temperature from a sensor
float read_temperature() {
    // Simulate a temperature value between 20.0 and 30.0
    return (rand() % 100) / 10.0 + 20.0;
}

// Function to display the temperature
void display_temperature(float temperature) {
    printf("Current Temperature: %.2f°C\n", temperature);
}

// Function to check if the temperature is above the threshold
void check_temperature(float temperature) {
    if (temperature > TEMP_THRESHOLD) {
        printf("Warning: Temperature exceeded the normal threshold of %.2f°C!\n", TEMP_THRESHOLD);
    } else {
        printf("Temperature is within the safe range.\n");
    }
}

// Main monitoring function
void temperature_monitor() {
    printf("Temperature Monitor Started...\n");
    printf("Monitoring interval set to %d seconds. Press Ctrl+C to stop.\n", SAMPLING_INTERVAL);
    
    // Seed for random number generation
    srand(time(NULL));

    // Start an infinite loop for monitoring
    while (1) {
        // Read the current temperature
        float current_temperature = read_temperature();

        // Display the temperature and check its status
        display_temperature(current_temperature);
        check_temperature(current_temperature);

        // Sleep for the defined interval
        sleep(SAMPLING_INTERVAL);
    }
}

int main() {
    // Start the temperature monitoring
    temperature_monitor();
    return 0;
}