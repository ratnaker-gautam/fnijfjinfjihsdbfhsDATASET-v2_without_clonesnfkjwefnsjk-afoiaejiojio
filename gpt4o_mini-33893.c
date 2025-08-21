//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100
#define TEMPERATURE_THRESHOLD 75.0  // Alert threshold
#define LOG_FILE "temperature_log.txt"

// Function to simulate getting temperature from a sensor
float get_temperature_reading() {
    return (rand() % 100) * 1.0;  // Simulates temperature readings between 0-99
}

// Function to log temperature to a file
void log_temperature(float temperature) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }
    fprintf(file, "Temperature: %.2f°C - Timestamp: %ld\n", temperature, time(NULL));
    fclose(file);
}

// Function to show alert for high temperature
void check_temperature_alert(float temperature) {
    if (temperature > TEMPERATURE_THRESHOLD) {
        printf("ALERT: High temperature detected! Current Temperature: %.2f°C\n", temperature);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    float temperature_readings[MAX_READINGS];
    int readings_count = 0;

    printf("Temperature Monitor Started. Monitoring...\n");

    while (readings_count < MAX_READINGS) {
        // Get a new temperature reading
        float current_temperature = get_temperature_reading();
        temperature_readings[readings_count] = current_temperature;

        // Log the temperature
        log_temperature(current_temperature);

        // Check for high temperature alert
        check_temperature_alert(current_temperature);

        // Increment the count of readings
        readings_count++;

        // Simulate a delay for next reading (1 second)
        sleep(1);
    }

    // Print out all readings
    printf("All temperature readings collected:\n");
    for (int i = 0; i < readings_count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, temperature_readings[i]);
    }

    printf("Temperature Monitor Finished. Exiting...\n");
    return 0;
}