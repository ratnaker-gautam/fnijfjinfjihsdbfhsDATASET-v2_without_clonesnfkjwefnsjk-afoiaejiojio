//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0
#define THRESHOLD 80

// Function Prototypes
void displayTemperature(int temperature);
void logTemperature(int temperature);
void alarmSystem(int temperature);
void generateRandomTemperature(int *temperature);

int main() {
    int temperature;
    
    // Seed the random number generator for temperature simulation
    srand(time(NULL));
    
    printf("Initializing Temperature Monitoring System...\n");
    sleep(1);
    
    while (1) {
        // Generate a random temperature
        generateRandomTemperature(&temperature);
        
        // Display the current temperature
        displayTemperature(temperature);
        
        // Log the temperature for record-keeping
        logTemperature(temperature);
        
        // Check if the temperature crosses the threshold
        if (temperature > THRESHOLD) {
            alarmSystem(temperature);
        }
        
        // Sleep for a while before the next reading (simulating a real sensor)
        sleep(2);
    }
    
    return 0;
}

// Function to display the temperature
void displayTemperature(int temperature) {
    printf("Current Temperature: %d °C\n", temperature);
}

// Function to log the temperature to a file
void logTemperature(int temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Logged Temperature: %d °C at %ld\n", temperature, time(NULL));
    fclose(file);
}

// Function for the alarm system when the temperature is too high
void alarmSystem(int temperature) {
    printf("!! ALERT !! High Temperature Detected: %d °C\n", temperature);
    printf("!! Activating cooling system !!\n");
    // Code for activating a cooling system can be implemented here
}

// Function to generate a random temperature
void generateRandomTemperature(int *temperature) {
    *temperature = rand() % (MAX_TEMPERATURE + 1);  // Random value between 0 and MAX_TEMPERATURE
}