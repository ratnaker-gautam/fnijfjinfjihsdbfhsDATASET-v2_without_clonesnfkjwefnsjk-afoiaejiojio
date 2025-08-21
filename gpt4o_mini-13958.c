//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MONITOR_INTERVAL 5 // interval in seconds
#define TEMP_LOG_FILE "temperature_log.txt"

// Function to simulate obtaining the current temperature
float get_current_temperature() {
    // Simulating temperature reading with a random float between -10 and 40
    return (float)(rand() % 500) / 10.0 - 10.0;
}

// Function to log temperature to a file
void log_temperature(float temperature) {
    FILE *file = fopen(TEMP_LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timestamp[26];
    strftime(timestamp, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    fprintf(file, "[%s] Temperature: %.2f°C\n", timestamp, temperature);
    fclose(file);
}

// Function to display the current temperature on the console
void display_temperature(float temperature) {
    printf("Current Temperature: %.2f°C\n", temperature);
}

// Main function to run the temperature monitor
int main() {
    printf("Temperature Monitor Program\n");
    printf("Monitoring every %d seconds...\n", MONITOR_INTERVAL);

    // Seed the random number generator
    srand(time(0));
    
    while (1) {
        // Get the current temperature
        float current_temp = get_current_temperature();

        // Log the temperature to a file
        log_temperature(current_temp);

        // Display the current temperature
        display_temperature(current_temp);

        // Sleep for the specified interval
        sleep(MONITOR_INTERVAL);
    }
    
    return 0; // This return won't actually be reached because of the infinite loop
}