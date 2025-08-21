//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD 30.0

typedef struct {
    int id;
    float temperature;
} TemperatureSensor;

void initializeSensors(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
    }
}

float readTemperature(int sensorId) {
    // Simulate reading temperature (adjust the equation as necessary for your needs)
    return (float)(rand() % 50); // Generates a random temperature between 0 and 49
}

void displayTemperatures(TemperatureSensor sensors[], int count) {
    printf("Current Temperatures:\n");
    for (int i = 0; i < count; i++) {
        printf("Sensor ID: %d - Temperature: %.2f °C\n", sensors[i].id, sensors[i].temperature);
    }
    printf("\n");
}

void checkAlertConditions(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("ALERT: Sensor ID: %d has exceeded the temperature limit! Current Temperature: %.2f °C\n",
                   sensors[i].id, sensors[i].temperature);
        }
    }
}

void logTemperature(TemperatureSensor sensors[], int count) {
    FILE *logFile = fopen("temperature_log.txt", "a");
    if (!logFile) {
        perror("Failed to open log file");
        return;
    }
    
    time_t now = time(NULL);
    fprintf(logFile, "Log Entry - %s", ctime(&now));
    for (int i = 0; i < count; i++) {
        fprintf(logFile, "Sensor ID: %d - Temperature: %.2f °C\n", sensors[i].id, sensors[i].temperature);
    }
    fprintf(logFile, "\n");
    fclose(logFile);
}

int main() {
    TemperatureSensor sensors[MAX_SENSORS];
    initializeSensors(sensors, MAX_SENSORS);
    
    printf("Temperature Monitoring System\n");
    printf("==============================\n");
    
    while (1) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            sensors[i].temperature = readTemperature(sensors[i].id);
        }
        
        displayTemperatures(sensors, MAX_SENSORS);
        checkAlertConditions(sensors, MAX_SENSORS);
        logTemperature(sensors, MAX_SENSORS);
        
        printf("Sleeping for 5 seconds...\n\n");
        sleep(5); // Pause for 5 seconds before the next reading
    }
    
    return 0;
}