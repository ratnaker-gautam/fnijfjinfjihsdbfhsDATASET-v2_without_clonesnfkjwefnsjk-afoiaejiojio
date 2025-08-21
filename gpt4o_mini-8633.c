//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define TEMP_LIMIT 75  // Set a temperature limit for monitoring
#define LOG_FILE "temperature_log.txt"  // File to log temperature readings

// Function to simulate reading temperature from a sensor
float readTemperature() {
    // Generate a random temperature value between 60 and 90
    return (rand() % 31) + 60;
}

// Function to log temperature to a file
void logTemperature(float temperature) {
    FILE *file = fopen(LOG_FILE, "a");  // Open file in append mode
    if (file != NULL) {
        time_t current_time;
        char* c_time_string;

        // Get the current time
        current_time = time(NULL);
        c_time_string = ctime(&current_time);  // Convert to readable format

        // Write to log
        fprintf(file, "Time: %sTemperature: %.2f°\n", c_time_string, temperature);
        fclose(file);  // Close the file
    } else {
        printf("Error opening log file!\n");
    }
}

// Function to alert if temperature exceeds limit
void checkTemperature(float temperature) {
    if (temperature > TEMP_LIMIT) {
        printf("Warning: Temperature exceeded limit! Current Temperature: %.2f°\n", temperature);
    } else {
        printf("Current Temperature: %.2f° - All systems normal.\n", temperature);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    printf("=== Temperature Monitor ===\n");
    printf("Monitoring system temperature...\n");

    // Run the monitoring loop
    for (int i = 0; i < 10; i++) {  // Monitor for 10 readings
        float currentTemperature = readTemperature();  // Read the temperature
        logTemperature(currentTemperature);  // Log the temperature
        checkTemperature(currentTemperature);  // Check if it exceeds the limit
        sleep(1);  // Wait for 1 second before next reading
    }

    printf("Monitoring Session Complete. Check the log file for details.\n");
    return 0;
}