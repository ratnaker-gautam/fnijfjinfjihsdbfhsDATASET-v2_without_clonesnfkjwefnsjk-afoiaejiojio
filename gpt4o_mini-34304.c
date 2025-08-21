//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Constants
#define MAX_TEMP 100
#define MIN_TEMP -30
#define TEMPERATURE_READ_INTERVAL 2

// Function prototypes
float readTemperature();
void displayTemperature(float temp);
void logTemperature(float temp);
void monitorTemperature();

// Struct for holding temperature log information
typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureLog;

// Global variables
TemperatureLog logs[MAX_TEMP];
int logIndex = 0;

// Main function
int main() {
    printf("Welcome to the C Temperature Monitor Program\n");
    monitorTemperature();
    return 0;
}

// Function to simulate temperature reading
float readTemperature() {
    // Simulate fluctuating temperature readings
    return ((rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP) + ((float)(rand() % 100) / 100);
}

// Function to display the temperature on the console
void displayTemperature(float temp) {
    printf("Current Temperature: %.2f°C\n", temp);
}

// Function to log temperature readings
void logTemperature(float temp) {
    if (logIndex < MAX_TEMP) {
        logs[logIndex].temperature = temp;
        logs[logIndex].timestamp = time(NULL);
        logIndex++;
    } else {
        printf("Log is full, unable to log more temperatures.\n");
    }
}

// Function to monitor temperature readings
void monitorTemperature() {
    float currentTemp;
    while (1) {
        currentTemp = readTemperature();
        displayTemperature(currentTemp);
        logTemperature(currentTemp);
        
        // Sleep for the defined interval
        sleep(TEMPERATURE_READ_INTERVAL);
        
        // Optionally, print log summary after every 5 readings
        if (logIndex % 5 == 0 && logIndex != 0) {
            printf("\nTemperature Log Summary:\n");
            for (int i = 0; i < logIndex; i++) {
                printf("Log %d: Temperature: %.2f°C, Timestamp: %s", 
                       i + 1, logs[i].temperature, ctime(&logs[i].timestamp));
            }
            printf("\n");
        }
    }
}