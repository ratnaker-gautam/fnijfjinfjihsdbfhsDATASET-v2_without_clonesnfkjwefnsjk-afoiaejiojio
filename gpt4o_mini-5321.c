//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

#define MAX_TEMP_THRESHOLD 80
#define MIN_TEMP_THRESHOLD 20

typedef struct {
    float temperature;
    char status[50];
} TempMonitor;

void updateTemperature(TempMonitor *monitor) {
    // Simulate fetching temperature from a cyberpunk sensor
    monitor->temperature = (rand() % 100) + (rand() % 100) / 100.0;

    // Update status based on temperature
    if (monitor->temperature > MAX_TEMP_THRESHOLD) {
        snprintf(monitor->status, sizeof(monitor->status), "Warning: Overheat! (%.2f°C)", monitor->temperature);
    } else if (monitor->temperature < MIN_TEMP_THRESHOLD) {
        snprintf(monitor->status, sizeof(monitor->status), "Warning: Too Cool! (%.2f°C)", monitor->temperature);
    } else {
        snprintf(monitor->status, sizeof(monitor->status), "Temperature Normal: (%.2f°C)", monitor->temperature);
    }
}

void displayMonitor(TempMonitor *monitor) {
    printf("--------------------------------------------------\n");
    printf("       Cyberpunk Temperature Monitor               \n");
    printf("--------------------------------------------------\n");
    printf("Current Temperature: %.2f°C\n", monitor->temperature);
    printf("Status: %s\n", monitor->status);
    printf("--------------------------------------------------\n");
}

void signalHandler(int signo) {
    printf("Shutting down the Temperature Monitor...\n");
    exit(0);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    signal(SIGINT, signalHandler); // Handle user interruption

    TempMonitor monitor;

    puts("Initializing Cyberpunk Temperature Monitoring System...");
    sleep(1);

    while (1) {
        updateTemperature(&monitor);
        displayMonitor(&monitor);
        
        // Log temperature to a file (simulate cyberpunk datastream)
        FILE *logFile = fopen("temperature_log.txt", "a");
        if (logFile) {
            fprintf(logFile, "Temperature: %.2f°C, Status: %s\n", monitor.temperature, monitor.status);
            fclose(logFile);
        } else {
            printf("Error writing to log file!\n");
        }

        sleep(5); // Wait for 5 seconds before the next read
    }

    return 0;
}