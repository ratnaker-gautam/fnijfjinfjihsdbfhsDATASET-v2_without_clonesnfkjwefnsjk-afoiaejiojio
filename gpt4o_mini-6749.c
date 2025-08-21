//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100

typedef struct {
    float readings[MAX_READINGS];
    int count;
    float min_temp;
    float max_temp;
    float avg_temp;
} TemperatureMonitor;

void initialize_monitor(TemperatureMonitor* monitor) {
    monitor->count = 0;
    monitor->min_temp = 1000.0;  // Arbitrarily high value
    monitor->max_temp = -1000.0; // Arbitrarily low value
    monitor->avg_temp = 0.0;
}

void add_reading(TemperatureMonitor* monitor, float temperature) {
    if (monitor->count < MAX_READINGS) {
        monitor->readings[monitor->count] = temperature;
        monitor->count++;

        // Update min and max
        if (temperature < monitor->min_temp) {
            monitor->min_temp = temperature;
        }
        if (temperature > monitor->max_temp) {
            monitor->max_temp = temperature;
        }

        // Update average
        float total = 0.0;
        for (int i = 0; i < monitor->count; i++) {
            total += monitor->readings[i];
        }
        monitor->avg_temp = total / monitor->count;
    } else {
        printf("Max readings reached. Cannot add more temperatures.\n");
    }
}

void display_readings(const TemperatureMonitor* monitor) {
    printf("Temperature Readings:\n");
    for (int i = 0; i < monitor->count; i++) {
        printf("%.2f°C\n", monitor->readings[i]);
    }
}

void display_statistics(const TemperatureMonitor* monitor) {
    printf("Statistics:\n");
    printf("Min Temperature: %.2f°C\n", monitor->min_temp);
    printf("Max Temperature: %.2f°C\n", monitor->max_temp);
    printf("Average Temperature: %.2f°C\n", monitor->avg_temp);
}

int main() {
    TemperatureMonitor monitor;
    initialize_monitor(&monitor);

    srand(time(NULL)); // Seed for random temperature generation

    for (int i = 0; i < 10; i++) { // Simulate 10 temperature readings
        float temperature = (rand() % 3000) / 100.0; // Random temp from 0.00 to 30.00 °C
        printf("New Reading: %.2f°C\n", temperature);
        add_reading(&monitor, temperature);
    }

    display_readings(&monitor);
    display_statistics(&monitor);

    return 0;
}