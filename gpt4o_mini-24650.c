//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD 30.0

typedef struct {
    int id;
    float temperature;
} Sensor;

void initializeSensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i;
        sensors[i].temperature = 20.0 + (rand() % 150) / 10.0; // Simulate temperature
    }
}

void readTemperature(Sensor *sensor) {
    // Simulating a temperature read
    sensor->temperature = 20.0 + (rand() % 150) / 10.0; // New random temperature
}

void displaySensorStatus(Sensor sensors[], int count) {
    printf("Sensor ID\tTemperature (°C)\n");
    printf("=================================\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t\t%.2f\n", sensors[i].id, sensors[i].temperature);
    }
    printf("=================================\n");
}

void checkForAlerts(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("Alert! Sensor ID %d has exceeded the threshold with a temperature of %.2f°C.\n", 
                    sensors[i].id, sensors[i].temperature);
        }
    }
}

int main() {
    Sensor sensors[MAX_SENSORS];
    
    // Initialize random number generator
    srand(time(NULL)); 

    // Initialize sensors
    initializeSensors(sensors, MAX_SENSORS);

    while (1) {
        // Read temperature from each sensor
        for (int i = 0; i < MAX_SENSORS; i++) {
            readTemperature(&sensors[i]);
        }

        // Display sensor status
        displaySensorStatus(sensors, MAX_SENSORS);

        // Check for any alerts
        checkForAlerts(sensors, MAX_SENSORS);

        // Wait for 2 seconds before the next read
        sleep(2);
    }

    return 0; // Although this will never be reached in this example
}