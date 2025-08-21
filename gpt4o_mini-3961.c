//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>      // For sleep function
#include <time.h>       // For generating random temperatures

#define TEMP_LIMIT_HIGH 30      // High temperature limit
#define TEMP_LIMIT_LOW 0        // Low temperature limit
#define POLLING_INTERVAL 2       // Interval to check temperature

// Function declarations
float generate_random_temperature();
void check_temperature(float temperature);
void display_temperature(float temperature);
void log_temperature(float temperature);

int main(void) {
    float current_temperature;

    // Introduction to the program
    printf("Welcome to the Shape-Shifting Temperature Monitor!\n");
    printf("Monitoring room temperature in real-time...\n\n");

    // Infinite loop to monitor temperature
    while (1) {
        // Generate a random temperature
        current_temperature = generate_random_temperature();
        
        // Display and check the temperature
        display_temperature(current_temperature);
        check_temperature(current_temperature);
        
        // Log the temperature info
        log_temperature(current_temperature);
        
        // Wait for a specified interval before the next reading
        sleep(POLLING_INTERVAL);
    }
    
    return 0; // End of the program (though this will effectively never be reached)
}

// Function to generate a random temperature between limits
float generate_random_temperature() {
    // Seed the random number generator
    srand(time(NULL) ^ getpid());
    return (float)(rand() % (TEMP_LIMIT_HIGH + 1 - TEMP_LIMIT_LOW)) + TEMP_LIMIT_LOW;
}

// Function to check the temperature limits
void check_temperature(float temperature) {
    if (temperature > TEMP_LIMIT_HIGH) {
        printf("Warning: Temperature is too high! (%.2f°C)\n", temperature);
    } else if (temperature < TEMP_LIMIT_LOW) {
        printf("Warning: Temperature is too low! (%.2f°C)\n", temperature);
    } else {
        printf("Temperature is within the normal range. (%.2f°C)\n", temperature);
    }
}

// Function to display temperature readings
void display_temperature(float temperature) {
    printf("Current Temperature: %.2f°C\n", temperature);
}

// Function to log the temperature reading into a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a"); // Append mode
    if (file != NULL) {
        time_t now;
        time(&now); // Get current time
        fprintf(file, "Temperature: %.2f°C at %s", temperature, ctime(&now));
        fclose(file);
    } else {
        printf("Error opening log file!\n");
    }
}