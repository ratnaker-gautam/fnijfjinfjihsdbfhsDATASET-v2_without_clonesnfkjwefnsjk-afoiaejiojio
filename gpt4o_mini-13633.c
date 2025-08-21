//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP -30
#define ALERT_INTERVAL 5

// Structure to hold temperature data
typedef struct {
    float current_temp;
    time_t last_alert_time;
} TempMonitor;

// Function to simulate reading temperature from an external sensor
float read_temperature() {
    // Simulate a temperature reading with some noise
    float noise = (rand() % 200 - 100) / 10.0; // Random noise between -10.0 and 10.0
    float base_temp = 20.0; // Base temperature in post-apocalyptic world
    return base_temp + noise;
}

// Function to check and alert based on the temperature reading
void check_temperature(TempMonitor *monitor) {
    if (monitor->current_temp > MAX_TEMP) {
        time_t current_time = time(NULL);
        if (difftime(current_time, monitor->last_alert_time) > ALERT_INTERVAL) {
            printf("ALERT: Temperature is too high! Current: %.2f\n", monitor->current_temp);
            monitor->last_alert_time = current_time;
        }
    } else if (monitor->current_temp < MIN_TEMP) {
        time_t current_time = time(NULL);
        if (difftime(current_time, monitor->last_alert_time) > ALERT_INTERVAL) {
            printf("ALERT: Temperature is too low! Current: %.2f\n", monitor->current_temp);
            monitor->last_alert_time = current_time;
        }
    } else {
        printf("Temperature is normal: %.2f\n", monitor->current_temp);
    }
}

// Function to initialize the temperature monitor
void init_monitor(TempMonitor *monitor) {
    monitor->current_temp = 0.0;
    monitor->last_alert_time = time(NULL);
}

int main() {
    srand(time(NULL)); // Initialize random seed

    TempMonitor monitor;
    init_monitor(&monitor);

    printf("Temperature Monitor for the Post-Apocalyptic World\n");
    printf("---------------------------------------------------\n");

    while (1) {
        monitor.current_temp = read_temperature(); // Read the current temperature
        check_temperature(&monitor); // Check and alert if necessary

        sleep(1); // Wait a second before the next reading
    }

    return 0;
}