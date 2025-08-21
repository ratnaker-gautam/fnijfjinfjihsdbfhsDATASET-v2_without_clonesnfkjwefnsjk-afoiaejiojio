//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define TEMP_THRESHOLD 75  // Threshold for alerting high temperature

typedef struct {
    float temperatures[MAX_TEMPERATURES];
    int count;
} TemperatureLog;

void initializeLog(TemperatureLog *log) {
    log->count = 0;
}

void recordTemperature(TemperatureLog *log, float temperature) {
    if (log->count < MAX_TEMPERATURES) {
        log->temperatures[log->count] = temperature;
        log->count++;
    } else {
        printf("Temperature log is full! Cannot record more temperatures.\n");
    }
}

void generateRandomTemperature(float *temp) {
    *temp = (rand() % 1000) / 10.0; // random temperature between 0.0 and 100.0
}

void displayTemperatureLog(const TemperatureLog *log) {
    printf("\nTemperature Log:\n");
    for (int i = 0; i < log->count; i++) {
        printf("Temperature %d: %.2f °C\n", i + 1, log->temperatures[i]);
    }
}

void analyzeTemperatures(const TemperatureLog *log) {
    float sum = 0.0, min = 1000.0, max = -1000.0;
    int aboveThresholdCount = 0;

    for (int i = 0; i < log->count; i++) {
        sum += log->temperatures[i];

        if (log->temperatures[i] < min) {
            min = log->temperatures[i];
        }

        if (log->temperatures[i] > max) {
            max = log->temperatures[i];
        }

        if (log->temperatures[i] > TEMP_THRESHOLD) {
            aboveThresholdCount++;
        }
    }

    float average = sum / log->count;

    printf("\nTemperature Analysis:\n");
    printf("Average Temperature: %.2f °C\n", average);
    printf("Minimum Temperature: %.2f °C\n", min);
    printf("Maximum Temperature: %.2f °C\n", max);
    printf("Number of times above threshold (%.2f °C): %d\n", TEMP_THRESHOLD, aboveThresholdCount);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    TemperatureLog log;
    initializeLog(&log);
    
    int duration = 10;  // Simulate for 10 intervals (e.g., minutes)
    for (int i = 0; i < duration; i++) {
        float temperature;
        generateRandomTemperature(&temperature);
        recordTemperature(&log, temperature);
        printf("Recorded Temperature: %.2f °C\n", temperature);
    }
    
    displayTemperatureLog(&log);
    analyzeTemperatures(&log);

    return 0;
}