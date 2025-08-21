//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <signal.h>
#include <string.h>

#define MAX_SENSORS 10
#define THRESHOLD 70.0 // Temperature threshold in Fahrenheit
#define SLEEP_INTERVAL 5 // Sleep interval in seconds

// Function prototypes
void handle_signal(int signal);
void read_temperature(float *temperatures, int sensor_count);
float get_average_temperature(float *temperatures, int sensor_count);
void alert_high_temperature(float temperature);
void log_error(const char *message);

// Global variable to track if the monitoring should continue
volatile bool keep_running = true;

// Signal handler for graceful exit
void handle_signal(int signal) {
    if (signal == SIGINT) {
        keep_running = false;
    }
}

// Function to read temperatures from simulated sensors
void read_temperature(float *temperatures, int sensor_count) {
    for (int i = 0; i < sensor_count; i++) {
        temperatures[i] = (rand() % 100) + ((float)(rand() % 100) / 100); // Random temperature between 0 and 100
    }
}

// Function to calculate the average temperature
float get_average_temperature(float *temperatures, int sensor_count) {
    float total = 0.0;
    for (int i = 0; i < sensor_count; i++) {
        total += temperatures[i];
    }
    return total / sensor_count;
}

// Function to alert the user if the temperature exceeds the threshold
void alert_high_temperature(float temperature) {
    printf("Alert: High temperature detected! Current temperature: %.2f°F\n", temperature);
}

// Function to log errors to a file
void log_error(const char *message) {
    FILE *file = fopen("temperature_monitor_errors.log", "a");
    if (file != NULL) {
        fprintf(file, "Error: %s\n", message);
        fclose(file);
    } else {
        perror("Could not open log file");
    }
}

int main() {
    signal(SIGINT, handle_signal);

    float temperatures[MAX_SENSORS];
    int sensor_count = MAX_SENSORS;

    printf("Starting temperature monitoring system...\n");

    while (keep_running) {
        read_temperature(temperatures, sensor_count);
        
        float average_temperature = get_average_temperature(temperatures, sensor_count);
        printf("Average temperature: %.2f°F\n", average_temperature);

        if (average_temperature > THRESHOLD) {
            alert_high_temperature(average_temperature);
            log_error("Average temperature exceeded the threshold.");
        }

        sleep(SLEEP_INTERVAL);
    }

    printf("Temperature monitoring system stopped.\n");
    return 0;
}