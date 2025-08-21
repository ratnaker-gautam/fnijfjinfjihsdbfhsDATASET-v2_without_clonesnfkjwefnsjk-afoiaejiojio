//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TEMPERATURE_SAMPLES 1000
#define MAX_TEMPERATURE_NAME_LENGTH 50

typedef struct {
    char name[MAX_TEMPERATURE_NAME_LENGTH];
    int sample_count;
    double samples[MAX_TEMPERATURE_SAMPLES];
} TemperatureMonitor;

void temperature_monitor_initialize(TemperatureMonitor* monitor) {
    strcpy(monitor->name, "Unnamed");
    monitor->sample_count = 0;
    for (int i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
        monitor->samples[i] = 0.0;
    }
}

void temperature_monitor_add_sample(TemperatureMonitor* monitor, double sample) {
    if (monitor->sample_count >= MAX_TEMPERATURE_SAMPLES) {
        printf("Error: Maximum number of samples reached.\n");
        return;
    }
    monitor->samples[monitor->sample_count++] = sample;
}

void temperature_monitor_print_samples(TemperatureMonitor* monitor) {
    printf("Temperature samples for %s:\n", monitor->name);
    for (int i = 0; i < monitor->sample_count; i++) {
        printf("%d: %.2f\n", i + 1, monitor->samples[i]);
    }
}

int main() {
    TemperatureMonitor monitor;
    temperature_monitor_initialize(&monitor);

    int choice;
    do {
        printf("1. Add sample\n");
        printf("2. Print samples\n");
        printf("3. Rename monitor\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter sample temperature: ");
                double sample;
                scanf("%lf", &sample);
                temperature_monitor_add_sample(&monitor, sample);
                break;
            case 2:
                temperature_monitor_print_samples(&monitor);
                break;
            case 3:
                printf("Enter new name for temperature monitor: ");
                scanf("%s", monitor.name);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}