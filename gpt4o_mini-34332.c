//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_RECORDS 100
#define TEMP_THRESHOLD 75.0

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureRecord;

typedef struct {
    TemperatureRecord records[MAX_RECORDS];
    int count;
} TemperatureLog;

void initializeLog(TemperatureLog* log) {
    log->count = 0;
}

void addTemperatureRecord(TemperatureLog* log, float temperature) {
    if (log->count < MAX_RECORDS) {
        log->records[log->count].timestamp = time(NULL);
        log->records[log->count].temperature = temperature;
        log->count++;
    } else {
        printf("Log is full. Cannot add more records.\n");
    }
}

void displayTemperatures(const TemperatureLog* log) {
    printf("Temperature Records:\n");
    printf("Timestamp\t\t\tTemperature\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < log->count; i++) {
        char time_str[26];
        ctime_r(&log->records[i].timestamp, time_str);
        time_str[24] = '\0';  // Remove the newline character
        printf("%s\t%.2f °F\n", time_str, log->records[i].temperature);
    }
}

void checkTemperatureThreshold(const TemperatureLog* log) {
    for (int i = 0; i < log->count; i++) {
        if (log->records[i].temperature > TEMP_THRESHOLD) {
            printf("Warning: Temperature exceeded threshold! Recorded: %.2f °F\n", 
                   log->records[i].temperature);
        }
    }
}

float readTemperature() {
    // Simulate temperature reading from a sensor.
    return (rand() % 100) + (float)(rand() % 100) / 100; // 0.00 to 99.99 °F
}

void monitorTemperature(TemperatureLog* log) {
    while (1) {
        float currentTemperature = readTemperature();
        addTemperatureRecord(log, currentTemperature);
        displayTemperatures(log);
        checkTemperatureThreshold(log);
        sleep(5);  // Wait 5 seconds before the next reading
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    TemperatureLog log;
    initializeLog(&log);
    
    printf("Starting temperature monitor...\n");
    
    monitorTemperature(&log);  // Start monitoring temperatures

    return 0;  // Code will never reach here because of the infinite loop in monitorTemperature
}