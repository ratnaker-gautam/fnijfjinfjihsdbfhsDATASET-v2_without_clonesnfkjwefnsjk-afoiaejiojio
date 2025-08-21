//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_READINGS 100
#define ALERT_THRESHOLD 75

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

typedef struct {
    TemperatureReading readings[MAX_READINGS];
    int count;
} TemperatureMonitor;

void initializeMonitor(TemperatureMonitor* monitor) {
    monitor->count = 0;
}

void recordTemperature(TemperatureMonitor* monitor, float temperature) {
    if (monitor->count < MAX_READINGS) {
        monitor->readings[monitor->count].timestamp = time(NULL);
        monitor->readings[monitor->count].temperature = temperature;
        monitor->count++;
    } else {
        printf("Warning: Maximum readings reached. Unable to record new temperature!\n");
    }
}

void printReadings(const TemperatureMonitor* monitor) {
    printf("\nTemperature Readings:\n");
    printf("Timestamp\t\tTemperature (C)\n");
    for (int i = 0; i < monitor->count; i++) {
        printf("%ld\t%.2f\n", monitor->readings[i].timestamp, monitor->readings[i].temperature);
    }
}

void checkAlerts(const TemperatureMonitor* monitor) {
    for (int i = 0; i < monitor->count; i++) {
        if (monitor->readings[i].temperature > ALERT_THRESHOLD) {
            printf("ALERT! Temperature exceeded threshold at %ld with %.2f C.\n",
                   monitor->readings[i].timestamp,
                   monitor->readings[i].temperature);
        }
    }
}

float simulateTemperature() {
    return (rand() % 100); // Simulate temperature between 0 and 99 degrees Celsius
}

int main() {
    srand(time(NULL)); // Seed random number generator
    TemperatureMonitor monitor;
    initializeMonitor(&monitor);

    printf("Temperature Monitor System Initialized\n");

    for (int i = 0; i < MAX_READINGS; i++) {
        float simulatedTemp = simulateTemperature();
        recordTemperature(&monitor, simulatedTemp);
        printf("Recorded Temperature: %.2f C\n", simulatedTemp);
        sleep(1); // simulate time gap between readings
    }

    printReadings(&monitor);
    checkAlerts(&monitor);

    return 0;
}