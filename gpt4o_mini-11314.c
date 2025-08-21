//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMPERATURE 100.0
#define MIN_TEMPERATURE 0.0
#define SENSOR_READ_INTERVAL 5 // seconds
#define LOG_FILE "temperature_log.txt"
#define NAME "Temperature Monitor"

void log_temperature(float temperature) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        time_t now = time(NULL);
        fprintf(file, "[%s] Temperature: %.2f°C\n", ctime(&now), temperature);
        fclose(file);
    } else {
        perror("Could not open log file");
    }
}

float read_sensor() {
    // Simulating sensor reading with random temperature generation
    return MIN_TEMPERATURE + (rand() / (RAND_MAX + 1.0)) * (MAX_TEMPERATURE - MIN_TEMPERATURE);
}

void display_temperature(float temperature) {
    if (temperature > 75.0) {
        printf("\033[1;31m"); // Red color for high temperatures
    } else if (temperature < 25.0) {
        printf("\033[1;34m"); // Blue color for low temperatures
    } else {
        printf("\033[1;32m"); // Green color for normal temperatures
    }
    printf("Current Temperature: %.2f°C\n", temperature);
    printf("\033[0m"); // Reset color
}

int main() {
    srand(time(0)); // Seed for random number generation
    printf("Welcome to %s!\n", NAME);
    printf("Monitoring temperature...\n");

    while (1) {
        float temperature = read_sensor();
        log_temperature(temperature);
        display_temperature(temperature);
        sleep(SENSOR_READ_INTERVAL);
    }

    return 0;
}