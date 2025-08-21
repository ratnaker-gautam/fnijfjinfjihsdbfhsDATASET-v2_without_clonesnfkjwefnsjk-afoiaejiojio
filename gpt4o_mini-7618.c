//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Structure to represent temperature data
typedef struct {
    float temperature;
    time_t timestamp;
} TemperatureData;

// Function prototypes
void initializeTemperatureMonitor();
float readTemperatureSensor();
void logTemperatureData(TemperatureData data);
int isTemperatureOutsideThreshold(float temperature, float minThreshold, float maxThreshold);

int main() {
    initializeTemperatureMonitor();

    float minThreshold = 18.0; // Minimum threshold
    float maxThreshold = 30.0; // Maximum threshold
    TemperatureData tempData;
    
    // Loop to continuously monitor temperature
    for (int i = 0; i < 10; i++) { // Monitor for 10 readings
        tempData.temperature = readTemperatureSensor();
        tempData.timestamp = time(NULL);

        logTemperatureData(tempData);
        
        if (isTemperatureOutsideThreshold(tempData.temperature, minThreshold, maxThreshold)) {
            printf("Warning! Temperature out of range: %.2f°C at %s\n", 
                   tempData.temperature, ctime(&tempData.timestamp));
        } else {
            printf("Temperature is normal: %.2f°C at %s\n", 
                   tempData.temperature, ctime(&tempData.timestamp));
        }

        sleep(1); // Wait for 1 second before the next reading
    }
    
    return 0;
}

// Function to initialize the temperature monitor
void initializeTemperatureMonitor() {
    printf("Temperature Monitor Initialized...\n");
    printf("Monitoring for temperature changes...\n");
}

// Function to simulate reading from a temperature sensor
float readTemperatureSensor() {
    // Here we simulate a temperature reading between 15 and 35 degrees Celsius
    return ((rand() % 2001) / 100.0) + 15; // Random temperature between 15.00 and 35.00
}

// Function to log temperature data, mimicking a simple database or file operation
void logTemperatureData(TemperatureData data) {
    FILE *logFile = fopen("temperature_log.txt", "a");
    if (logFile) {
        fprintf(logFile, "Temperature: %.2f°C, Timestamp: %s",
                data.temperature, ctime(&data.timestamp));
        fclose(logFile);
    } else {
        perror("Failed to open log file");
    }
}

// Function to check if the temperature is outside specified thresholds
int isTemperatureOutsideThreshold(float temperature, float minThreshold, float maxThreshold) {
    return (temperature < minThreshold || temperature > maxThreshold);
}