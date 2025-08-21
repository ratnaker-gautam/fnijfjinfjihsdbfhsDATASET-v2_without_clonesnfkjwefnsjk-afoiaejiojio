//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TEMP 100
#define MIN_TEMP -50
#define CHECK_INTERVAL 5 // in seconds

typedef struct {
    float current_temp;
    float min_temp;
    float max_temp;
} TemperatureMonitor;

void initialize_monitor(TemperatureMonitor *monitor, float initial_temp) {
    monitor->current_temp = initial_temp;
    monitor->min_temp = MIN_TEMP;
    monitor->max_temp = MAX_TEMP;
}

float read_temperature() {
    // Simulating temperature readings within a specific range
    return ((float)(rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP);
}

void update_temperature(TemperatureMonitor *monitor) {
    monitor->current_temp = read_temperature();
}

void display_temperature(const TemperatureMonitor *monitor) {
    printf("Current Temperature: %.2f°C\n", monitor->current_temp);
    printf("Minimum Temperature: %.2f°C\n", monitor->min_temp);
    printf("Maximum Temperature: %.2f°C\n", monitor->max_temp);
}

void log_temperature(const TemperatureMonitor *monitor) {
    FILE *fp = fopen("temperature_log.txt", "a+");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }
    fprintf(fp, "Temperature Record - Current: %.2f°C\n", monitor->current_temp);
    fclose(fp);
}

void check_bounds(const TemperatureMonitor *monitor) {
    if (monitor->current_temp > monitor->max_temp) {
        printf("Warning: Temperature exceeds maximum threshold!\n");
    } else if (monitor->current_temp < monitor->min_temp) {
        printf("Warning: Temperature falls below minimum threshold!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    TemperatureMonitor monitor;
    initialize_monitor(&monitor, read_temperature());

    while (1) {
        update_temperature(&monitor);
        display_temperature(&monitor);
        log_temperature(&monitor);
        check_bounds(&monitor);
        sleep(CHECK_INTERVAL);
    }

    return 0;
}