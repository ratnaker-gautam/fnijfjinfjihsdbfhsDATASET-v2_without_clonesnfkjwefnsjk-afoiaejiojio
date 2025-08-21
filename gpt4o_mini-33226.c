//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define LOG_SIZE 100
#define TEMP_MIN -10
#define TEMP_MAX 50

// Struct to hold log entry
typedef struct {
    time_t timestamp;
    float temperature;
} LogEntry;

// Global log of temperature readings
LogEntry temperatureLog[LOG_SIZE];
int logIndex = 0;

// Function to generate a random temperature
float generateRandomTemperature() {
    return TEMP_MIN + (rand() % (TEMP_MAX - TEMP_MIN + 1)) + ((float)(rand() % 100) / 100);
}

// Function to log the temperature entry
void logTemperature(float temperature) {
    if(logIndex < LOG_SIZE) {
        temperatureLog[logIndex].timestamp = time(NULL);
        temperatureLog[logIndex].temperature = temperature;
        logIndex++;
    } else {
        printf("Log is full! Clearing logs...\n");
        logIndex = 0; // Resetting the log
    }
}

// Function to print the log
void printLog() {
    printf("\n=========== Temperature Log ===========\n");
    printf("|  Timestamp            | Temperature  |\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < logIndex; i++) {
        char buffer[26];
        struct tm* tm_info;
        tm_info = localtime(&temperatureLog[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("| %s | %.2f °C      |\n", buffer, temperatureLog[i].temperature);
    }
    printf("========================================\n\n");
}

// Function to monitor the temperature
void monitorTemperature() {
    while (1) {
        float currentTemperature = generateRandomTemperature();
        printf("Current Temperature: %.2f °C\n", currentTemperature);
        logTemperature(currentTemperature);
        printLog();
        sleep(5); // Sleep for 5 seconds before the next reading
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the Genius Temperature Monitor!\n");
    printf("Monitoring temperatures in an experimental environment...\n\n");
    monitorTemperature();
    return 0;
}