//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_READINGS 100
#define THRESHOLD 30

typedef struct {
    float readings[MAX_READINGS];
    int count;
} TemperatureMonitor;

void initialize_monitor(TemperatureMonitor* monitor) {
    monitor->count = 0;
    for(int i = 0; i < MAX_READINGS; i++) {
        monitor->readings[i] = 0;
    }
}

void record_temperature(TemperatureMonitor* monitor, float temp) {
    if (monitor->count < MAX_READINGS) {
        monitor->readings[monitor->count] = temp;
        monitor->count++;
        printf("Recorded temperature: %.2f°C\n", temp);
    } else {
        printf("Error: Maximum readings reached, cannot record more temperatures.\n");
    }
}

void display_readings(const TemperatureMonitor* monitor) {
    printf("\nTemperature Readings:\n");
    for (int i = 0; i < monitor->count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, monitor->readings[i]);
    }
    printf("Total readings recorded: %d\n", monitor->count);
}

void check_threshold(const TemperatureMonitor* monitor) {
    for (int i = 0; i < monitor->count; i++) {
        if (monitor->readings[i] > THRESHOLD) {
            printf("Warning: Reading %d exceeded threshold with temperature %.2f°C\n", i + 1, monitor->readings[i]);
        }
    }
}

float get_temperature() {
    // Simulate getting a random temperature between 20 and 40 degrees Celsius
    return (rand() % 21) + 20; // Generates values from 20 to 40
}

int main() {
    TemperatureMonitor monitor;
    initialize_monitor(&monitor);

    printf("Welcome to the Temperature Monitor System!\n");
    printf("You may record up to %d temperature readings.\n", MAX_READINGS);
    
    for (int i = 0; i < MAX_READINGS; i++) {
        float temp = get_temperature();
        record_temperature(&monitor, temp);
        check_threshold(&monitor);
        display_readings(&monitor);
        // Sleep for 2 seconds before the next reading
        sleep(2);
    }

    printf("Monitoring session completed.\n");
    return 0;
}