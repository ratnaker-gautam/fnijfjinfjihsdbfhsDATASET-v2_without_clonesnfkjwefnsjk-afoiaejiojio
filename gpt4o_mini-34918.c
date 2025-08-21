//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READINGS 100

typedef struct {
    char* location;
    float temperature;
} TemperatureReading;

void logTemperature(FILE* file, TemperatureReading reading) {
    fprintf(file, "Location: %s, Temperature: %.2f°C\n", reading.location, reading.temperature);
}

void analyzeTemperature(TemperatureReading* readings, int count) {
    float thresholdHigh = 30.0;
    float thresholdLow = 15.0;
    
    for (int i = 0; i < count; i++) {
        if (readings[i].temperature > thresholdHigh) {
            printf("Elementary! The temperature in %s is uncommonly high at %.2f°C.\n",
                   readings[i].location, readings[i].temperature);
        } else if (readings[i].temperature < thresholdLow) {
            printf("Ah, a chilling observation! The temperature in %s has dropped to %.2f°C.\n",
                   readings[i].location, readings[i].temperature);
        } else {
            printf("A steady climate prevails at %s with a pleasant %.2f°C.\n",
                   readings[i].location, readings[i].temperature);
        }
    }
}

float generateTemperature(float base) {
    float variance = ((float)rand() / (float)(RAND_MAX)) * 10 - 5;  // +/- 5°C variance
    return base + variance;
}

void displayTemperatureReadings(const TemperatureReading* readings, int count) {
    printf("Temperature Readings:\n");
    for (int i = 0; i < count; i++) {
        printf("Location: %s, Temperature: %.2f°C\n", readings[i].location, readings[i].temperature);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    TemperatureReading readings[MAX_READINGS];
    
    readings[0].location = "Baker Street";
    readings[1].location = "221B Baker Street";
    readings[2].location = "The Science Lab";
    readings[3].location = "London Park";
    readings[4].location = "The Underground";

    for (int i = 0; i < 5; i++) {
        readings[i].temperature = generateTemperature(20.0); // Base temperature
    }

    FILE* logfile = fopen("temperature_log.txt", "w");
    if (logfile == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        logTemperature(logfile, readings[i]);
    }
    
    fclose(logfile);

    // Display and analyze temperature readings
    displayTemperatureReadings(readings, 5);
    analyzeTemperature(readings, 5);

    return 0;
}