//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
float readTemperature();
void logTemperature(float temperature);
void displayTemperature(float temperature);
void checkAndAlert(float temperature);

// Constants
#define TEMP_ALERT_THRESHOLD 75.0
#define LOG_FILE "temperature_log.txt"

// Main program
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Introduce the system
    printf("Welcome to the Temperature Monitoring System.\n\n");

    // Infinite loop to continuously monitor temperature
    while (1) {
        // Read the current temperature from the sensor
        float currentTemperature = readTemperature();

        // Log the temperature to a file
        logTemperature(currentTemperature);
        
        // Display the temperature to the console
        displayTemperature(currentTemperature);

        // Check if the temperature exceeds the alert threshold
        checkAndAlert(currentTemperature);

        // Simulate a delay for the next reading
        sleep(5); // 5 seconds delay
    }
    
    return 0;
}

// Function to simulate reading the temperature from a sensor
float readTemperature() {
    // Generate a random temperature between 60 and 85 degrees
    return 60.0 + (rand() % 2500) / 100.0; // between 60.00 and 85.00
}

// Function to log temperature to a file
void logTemperature(float temperature) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "Timestamp: %sTemperature: %.2f\n", ctime(&now), temperature);
    fclose(file);
}

// Function to display the temperature to the console
void displayTemperature(float temperature) {
    printf("Current Temperature: %.2f degrees\n", temperature);
}

// Function to check temperature against the alert threshold
void checkAndAlert(float temperature) {
    if (temperature > TEMP_ALERT_THRESHOLD) {
        printf("ALERT! Temperature exceeds threshold at %.2f degrees!\n", temperature);
    }
}