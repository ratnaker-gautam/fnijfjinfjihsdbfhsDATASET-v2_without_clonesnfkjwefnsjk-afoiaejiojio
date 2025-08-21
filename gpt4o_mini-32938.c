//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEMP_LIMIT_LOW 15  // Define lower temperature threshold
#define TEMP_LIMIT_HIGH 30 // Define upper temperature threshold

// Structure to hold temperature data
typedef struct {
    float current_temp;
    time_t timestamp;
} TemperatureReading;

// Function to simulate obtaining current temperature
float get_current_temperature() {
    // Simulate random temperature between 10 and 35
    return (float)(rand() % 261) / 10 + 10;
}

// Function to display temperature warning messages
void check_temperature(float temp) {
    if (temp < TEMP_LIMIT_LOW) {
        printf("Warning: Current temperature (%.2f°C) is below the minimum limit of %d°C.\n", temp, TEMP_LIMIT_LOW);
    } else if (temp > TEMP_LIMIT_HIGH) {
        printf("Warning: Current temperature (%.2f°C) exceeds the maximum limit of %d°C!\n", temp, TEMP_LIMIT_HIGH);
    } else {
        printf("Temperature (%.2f°C) is within normal range.\n", temp);
    }
}

// Function to log temperature reading to a file
void log_temperature(TemperatureReading reading) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        printf("Error opening log file!\n");
        return;
    }
    fprintf(file, "Temperature: %.2f°C, Time: %s", 
            reading.current_temp, ctime(&reading.timestamp)); // Log time and temperature
    fclose(file);
}

// Function to display a guide on how to use the temperature monitor
void display_guide() {
    printf("-----------------------------------------------------\n");
    printf("Welcome to the Curious C Temperature Monitor!\n");
    printf("This program monitors and logs the current temperature.\n");
    printf("The temperature readings are simulated.\n");
    printf("You will receive warnings if the temperature is out of range.\n");
    printf("The readings will be logged in 'temperature_log.txt'.\n");
    printf("-----------------------------------------------------\n");
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    display_guide();

    while (1) { // Infinite loop for continuous monitoring
        TemperatureReading reading;

        // Get current temperature and timestamp
        reading.current_temp = get_current_temperature();
        reading.timestamp = time(NULL);

        // Display and log the current temperature
        printf("\nCurrent temperature: %.2f°C\n", reading.current_temp);
        check_temperature(reading.current_temp);
        log_temperature(reading);

        // Wait for a while before the next reading
        printf("Waiting for the next reading...\n");
        sleep(3); // Sleep for 3 seconds
    }

    return 0; // End of program
}