//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Function to simulate temperature readings
float read_temperature() {
    // For demonstration purposes, we simulate a temperature reading between -10 and 40 degrees Celsius
    return (rand() % 501) / 10.0 - 10.0;
}

// Function to log temperature data to a file
void log_temperature(float temp, FILE *file) {
    if (file != NULL) {
        fprintf(file, "Temperature: %.1f°C\n", temp);
        fflush(file); // Ensure data is written immediately
    }
}

// Function to display warning messages
void check_temperature(float temp) {
    if (temp < 0) {
        printf("Warning: Temperature is below freezing point! (%.1f°C)\n", temp);
    } else if (temp > 35) {
        printf("Warning: Temperature is above normal! (%.1f°C)\n", temp);
    }
}

// Main function
int main() {
    FILE *file;
    char filename[] = "temperature_log.txt";
    file = fopen(filename, "a"); // Open the file in append mode

    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing.\n", filename);
        return 1; // Exit with error if file opening fails
    }

    printf("Starting temperature monitor...\n");

    // Infinite loop to keep monitoring the temperature
    while (1) {
        float current_temperature = read_temperature();

        // Log temperature to the file
        log_temperature(current_temperature, file);

        // Display current temperature
        printf("Current Temperature: %.1f°C\n", current_temperature);
        
        // Check and display warnings
        check_temperature(current_temperature);

        // Sleep for 5 seconds before the next reading
        sleep(5);
    }

    fclose(file); // This line would theoretically never be reached, it's for demonstration purposes
    return 0;
}