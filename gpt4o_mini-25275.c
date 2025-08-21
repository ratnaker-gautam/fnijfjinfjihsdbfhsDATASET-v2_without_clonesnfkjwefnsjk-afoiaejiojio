//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMP 100.0
#define MIN_TEMP -30.0

// Function to create a random temperature reading
float generate_random_temperature() {
    return ((float) rand() / RAND_MAX) * (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
}

// Function to log temperature to a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    time_t now = time(NULL);
    fprintf(file, "[%s] Temp: %.2f°C\n", ctime(&now), temperature);
    fclose(file);
}

// Function to alert if the temperature exceeds limits
void check_temperature(float temperature) {
    if (temperature > 80.0) {
        printf("Alert! High temperature detected: %.2f°C\n", temperature);
    } else if (temperature < 0.0) {
        printf("Alert! Low temperature detected: %.2f°C\n", temperature);
    }
}

// Function to display the temperature readings
void display_temperature(float temperature) {
    printf("Current Temperature: %.2f°C\n", temperature);
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Infinite loop to simulate continuous temperature monitoring
    while (1) {
        float current_temp = generate_random_temperature();
        
        // Display the temperature
        display_temperature(current_temp);

        // Log the temperature to a file
        log_temperature(current_temp);

        // Check for temperature alerts
        check_temperature(current_temp);

        // Pause for a brief moment before the next reading
        sleep(5);
    }

    return 0; // Mark the conclusion of the program
}