//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_TEMPERATURE_LOG 100
#define WARNING_THRESHOLD 75.0

typedef struct {
    float temperatureReadings[MAX_TEMPERATURE_LOG];
    int count;
} TemperatureLog;

void initializeLog(TemperatureLog *log) {
    log->count = 0;
}

bool logTemperature(TemperatureLog *log, float temperature) {
    if (log->count < MAX_TEMPERATURE_LOG) {
        log->temperatureReadings[log->count] = temperature;
        log->count++;
        return true;
    } else {
        return false;
    }
}

void displayLog(const TemperatureLog *log) {
    printf("Temperature Log:\n");
    for (int i = 0; i < log->count; i++) {
        printf("%.2f°C\n", log->temperatureReadings[i]);
    }
}

void checkTemperature(float temperature) {
    if (temperature > WARNING_THRESHOLD) {
        printf("Warning: High temperature detected! %.2f°C exceeds threshold of %.2f°C.\n", temperature, WARNING_THRESHOLD);
    }
}

float readTemperatureSensor() {
    // In actual implementations, this function would interface with a sensor.
    // Here we simulate with random temperature values.
    return (float)(rand() % 100); // Simulating a temperature between 0°C and 99°C.
}

void periodicMonitoring(TemperatureLog *log) {
    while (true) {
        float currentTemperature = readTemperatureSensor();
        printf("Current Temperature: %.2f°C\n", currentTemperature);

        if (logTemperature(log, currentTemperature)) {
            checkTemperature(currentTemperature);
        } else {
            printf("Temperature log is full!\n");
            break;
        }
        sleep(1); // Wait for 1 second between readings
    }
}

int main() {
    TemperatureLog temperatureLog;
    initializeLog(&temperatureLog);

    printf("Starting Temperature Monitoring...\n");

    periodicMonitoring(&temperatureLog);

    displayLog(&temperatureLog);
    
    return 0;
}