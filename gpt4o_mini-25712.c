//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMP 100.0 // Maximum safe temperature
#define MIN_TEMP 0.0   // Minimum safe temperature
#define CHECK_INTERVAL 2 // Interval to check temperature in seconds

// Function prototypes
float read_temperature();
void log_temperature(float temperature);

int main() {
    float current_temp;
    time_t rawtime;
    struct tm * timeinfo;

    printf("Temperature Monitor Initialized.\n");
    printf("Monitoring temperatures every %d seconds...\n\n", CHECK_INTERVAL);

    while (1) {
        current_temp = read_temperature();
        
        // Get current time for logging
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        printf("[%s] Current Temperature: %.2f°C\n", asctime(timeinfo), current_temp);
        
        // Log the temperature
        log_temperature(current_temp);
        
        // Check for temperature threshold
        if (current_temp > MAX_TEMP) {
            printf("ALERT: Temperature exceeds maximum threshold!\n");
        } else if (current_temp < MIN_TEMP) {
            printf("ALERT: Temperature falls below minimum threshold!\n");
        } else {
            printf("Temperature is within safe limits.\n");
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}

// Function to simulate reading the temperature
float read_temperature() {
    // Simulate a random temperature between -10°C and 110°C
    return ((float)(rand() % 120) - 10.0);
}

// Function to log the temperature to a file
void log_temperature(float temperature) {
    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "%.2f°C\n", temperature);
    fclose(log_file);
}