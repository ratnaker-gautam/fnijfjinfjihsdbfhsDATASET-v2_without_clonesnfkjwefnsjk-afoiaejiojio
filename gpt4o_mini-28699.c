//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define TEMP_THRESHOLD 75.0
#define MAX_READINGS 5
#define SLEEP_INTERVAL 2

volatile sig_atomic_t keep_running = 1;

void handle_sigint(int sig) {
    keep_running = 0;
}

float read_temperature() {
    // Simulate reading a temperature value (e.g., from a sensor)
    // Here we generate a random temperature value for demonstration.
    return (rand() % 100) + ((float)(rand() % 100) / 100);
}

void log_temperature(float temp) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing\n");
        return;
    }
    time_t now;
    time(&now);
    fprintf(file, "Time: %sTemperature: %.2f °F\n", ctime(&now), temp);
    fclose(file);
}

void alert_high_temperature(float temp) {
    printf("Alert! High temperature detected: %.2f °F\n", temp);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    signal(SIGINT, handle_sigint);  // Handle Ctrl+C interruption

    printf("Welcome to the Temperature Monitor\n");
    
    float temperature_readings[MAX_READINGS];
    int count = 0;

    while (keep_running) {
        float current_temp = read_temperature();
        printf("Current Temperature: %.2f °F\n", current_temp);

        // Log the temperature reading
        log_temperature(current_temp);

        // Detect high temperature
        if (current_temp > TEMP_THRESHOLD) {
            alert_high_temperature(current_temp);
        }

        // Store the temperature readings
        if (count < MAX_READINGS) {
            temperature_readings[count++] = current_temp;
        } else {
            // Shift readings to make space for new one
            for (int i = 1; i < MAX_READINGS; i++) {
                temperature_readings[i - 1] = temperature_readings[i];
            }
            temperature_readings[MAX_READINGS - 1] = current_temp;
        }

        // Calculate and display average temperature
        if (count > 0) {
            float sum = 0.0;
            for (int i = 0; i < MIN(count, MAX_READINGS); i++) {
                sum += temperature_readings[i];
            }
            printf("Average Temperature of last %d readings: %.2f °F\n", MIN(count, MAX_READINGS), sum / MIN(count, MAX_READINGS));
        }

        sleep(SLEEP_INTERVAL);  // Wait for a predefined interval
    }

    printf("Temperature Monitor stopped.\n");
    return 0;
}

int MIN(int a, int b) {
    return (a < b) ? a : b;
}