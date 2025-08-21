//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD 30.0

typedef struct {
    int id;
    float temperature; 
} Sensor;

void initializeSensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0; // Initialize temperature to 0
    }
}

float readTemperature(int sensorId) {
    // Simulate reading temperature from a sensor (in reality, this would interface with hardware)
    return (float)(rand() % 50); // Generate random temperature between 0 and 49
}

void checkTemperature(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].temperature = readTemperature(sensors[i].id);
        printf("Sensor ID: %d, Temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);

        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("[ALERT] Sensor ID: %d is above the threshold with %.2f°C!\n", sensors[i].id, sensors[i].temperature);
        }
    }
}

void logTemperatureData(Sensor sensors[], int count) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening log file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "Sensor ID: %d, Temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);
    }

    fclose(file);
}

int main() {
    Sensor sensors[MAX_SENSORS];
    initializeSensors(sensors, MAX_SENSORS);

    srand(time(NULL)); // Seed for random number generation

    while (1) {
        printf("\n--- Temperature Monitoring ---\n");
        checkTemperature(sensors, MAX_SENSORS);
        logTemperatureData(sensors, MAX_SENSORS);

        printf("Sleeping for 5 seconds...\n");
        sleep(5); // Delay for 5 seconds before the next reading
    }

    return 0; // This line is never reached due to infinite loop
}