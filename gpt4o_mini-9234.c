//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define LOW_THRESHOLD 0
#define HIGH_THRESHOLD 100
#define SLEEP_TIME 1 // Sleep time in seconds

typedef struct {
    double temperatures[MAX_TEMPERATURES];
    int count;
    double max;
    double min;
} TemperatureMonitor;

void initializeMonitor(TemperatureMonitor *monitor) {
    monitor->count = 0;
    monitor->max = LOW_THRESHOLD;
    monitor->min = HIGH_THRESHOLD;
}

void addTemperature(TemperatureMonitor *monitor, double temperature) {
    if (monitor->count < MAX_TEMPERATURES) {
        monitor->temperatures[monitor->count] = temperature;
        monitor->count++;
        if (temperature > monitor->max) {
            monitor->max = temperature;
        }
        if (temperature < monitor->min) {
            monitor->min = temperature;
        }
    } else {
        printf("Warning: Maximum number of temperature readings reached.\n");
    }
}

void printTemperatures(const TemperatureMonitor *monitor) {
    printf("\nTemperature Readings:\n");
    for (int i = 0; i < monitor->count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, monitor->temperatures[i]);
    }
    printf("Maximum Temperature: %.2f°C\n", monitor->max);
    printf("Minimum Temperature: %.2f°C\n", monitor->min);
}

double getRandomTemperature() {
    return (double)(rand() % (HIGH_THRESHOLD + 1));
}

int isWithinThreshold(double temperature) {
    return (temperature >= LOW_THRESHOLD && temperature <= HIGH_THRESHOLD);
}

int main() {
    TemperatureMonitor monitor;

    // Seed for random number generation
    srand(time(NULL));
    initializeMonitor(&monitor);

    printf("Temperature Monitor\n");
    printf("-------------------\n");

    while (1) {
        double temperature = getRandomTemperature();
        addTemperature(&monitor, temperature);

        printf("Current Temperature: %.2f°C ", temperature);
        if (isWithinThreshold(temperature)) {
            printf("- Within limits.\n");
        } else {
            printf("- Out of limits!\n");
        }

        printTemperatures(&monitor);

        // Wait for a specified amount of time before the next reading
        sleep(SLEEP_TIME);
    }

    return 0;
}