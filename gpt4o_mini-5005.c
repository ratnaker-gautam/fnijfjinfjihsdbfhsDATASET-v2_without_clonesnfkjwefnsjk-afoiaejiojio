//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0

// Function to generate realistic temperature readings (in Celsius)
float generate_temperature() {
    return ((float)rand() / RAND_MAX) * (MAX_TEMPERATURE - MIN_TEMPERATURE) + MIN_TEMPERATURE;
}

// Function to log temperature readings to a file
void log_temperature(float temperature) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        exit(EXIT_FAILURE);
    }
    time_t now;
    time(&now);
    fprintf(file, "Time: %sTemperature: %.2f°C\n", ctime(&now), temperature);
    fclose(file);
}

// Function to check temperature against thresholds and alert if needed
void check_temperature(float temperature) {
    if (temperature > 75) {
        fprintf(stderr, "Alert! High temperature detected: %.2f°C\n", temperature);
    } else if (temperature < 15) {
        fprintf(stderr, "Alert! Low temperature detected: %.2f°C\n", temperature);
    }
}

// Function to display a message in the style of Sherlock Holmes
void sherlock_message(float temperature) {
    if (temperature > 75) {
        printf("Elementary, my dear Watson! The temperature soars to a dangerous %.2f°C!\n", temperature);
    } else if (temperature < 15) {
        printf("A perplexing chill envelops the room, Watson! The mercury plunges to a frigid %.2f°C!\n", temperature);
    } else {
        printf("All is well, dear Watson. The temperature remains a stable %.2f°C!\n", temperature);
    }
}

// Main function to monitor temperature
int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Temperature Monitoring System!\n");

    while (1) {
        float current_temperature = generate_temperature();
        
        log_temperature(current_temperature);
        check_temperature(current_temperature);
        sherlock_message(current_temperature);
        
        sleep(5); // Pause for 5 seconds before the next reading
    }

    return 0;
}