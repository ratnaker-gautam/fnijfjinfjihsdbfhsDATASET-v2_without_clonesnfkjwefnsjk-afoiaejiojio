//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 5

typedef struct {
    char id[10];
    float temperature;
} TempSensor;

void initializeSensors(TempSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(sensors[i].id, sizeof(sensors[i].id), "Sensor%d", i + 1);
        sensors[i].temperature = 0.0;
    }
}

void simulateTemperature(TempSensor *sensor) {
    // Simulating temperature changes
    sensor->temperature = (rand() % 3000) / 100.0;  // Generates a value between 0.00 and 30.00
}

void displayTemperatures(TempSensor sensors[], int count) {
    printf("\nTemperature Readings:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %.2f °C\n", sensors[i].id, sensors[i].temperature);
    }
}

void alertHighTemperature(TempSensor *sensor, float threshold) {
    if (sensor->temperature > threshold) {
        printf("ALERT: %s has a high temperature of %.2f °C!\n", sensor->id, sensor->temperature);
    }
}

void logTemperature(TempSensor sensor) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file) {
        time_t now;
        time(&now);
        fprintf(file, "%s - %s: %.2f °C\n", ctime(&now), sensor.id, sensor.temperature);
        fclose(file);
    } else {
        printf("Error logging temperature for %s\n", sensor.id);
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    TempSensor sensors[MAX_SENSORS];
    float high_temp_threshold = 25.0; // High temperature threshold for alert
    int monitoring_time = 60; // Monitor for 60 seconds
    int interval = 5; // check temperatures every 5 seconds

    initializeSensors(sensors, MAX_SENSORS);
    time_t start_time = time(NULL);

    while (difftime(time(NULL), start_time) < monitoring_time) {
        printf("Monitoring...\n");
        
        for (int i = 0; i < MAX_SENSORS; i++) {
            simulateTemperature(&sensors[i]);
            displayTemperatures(sensors, MAX_SENSORS);
            alertHighTemperature(&sensors[i], high_temp_threshold);
            logTemperature(sensors[i]);
        }

        sleep(interval); // Wait for the specified interval
    }

    printf("Monitoring session ended.\n");
    return 0;
}