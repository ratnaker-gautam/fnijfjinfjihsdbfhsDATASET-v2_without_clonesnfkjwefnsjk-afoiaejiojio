//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_READINGS 100
#define WARNING_THRESHOLD 30.0
#define CRITICAL_THRESHOLD 40.0

typedef struct {
    time_t timestamp;
    float temperature;
} TemperatureReading;

void displayTitle() {
    printf("======================================\n");
    printf("          Temperature Monitor         \n");
    printf("        – by Alan Turing Style –      \n");
    printf("======================================\n");
}

void displayReading(const TemperatureReading *reading) {
    char timeStr[26];
    ctime_r(&reading->timestamp, timeStr);
    timeStr[24] = '\0';  // Remove the trailing newline
    printf("Timestamp: %s | Temperature: %.2f °C\n", timeStr, reading->temperature);
}

void logTemperature(TemperatureReading *readings, int *count, float temperature) {
    if (*count < MAX_READINGS) {
        readings[*count].timestamp = time(NULL);
        readings[*count].temperature = temperature;
        (*count)++;
    } else {
        printf("Maximum readings limit reached! Consider clearing logs.\n");
    }
}

void checkTemperature(float temperature) {
    if (temperature >= CRITICAL_THRESHOLD) {
        printf("CRITICAL ALERT! Temperature has exceeded %.2f °C!\n", CRITICAL_THRESHOLD);
    } else if (temperature >= WARNING_THRESHOLD) {
        printf("WARNING! Temperature has exceeded %.2f °C.\n", WARNING_THRESHOLD);
    }
}

float generateRandomTemperature() {
    return (float)(rand() % 501) / 10.0;  // Generates temperature between 0.0 and 50.0 °C
}

void displayReadings(const TemperatureReading *readings, int count) {
    printf("\n--- Temperature Log ---\n");
    for (int i = 0; i < count; i++) {
        displayReading(&readings[i]);
    }
}

int main() {
    TemperatureReading readings[MAX_READINGS];
    int count = 0;
    float temperature;
    srand(time(NULL));  // Seed the random number generator

    displayTitle();

    // Simulate temperature reading every 5 seconds for a duration of 10 minutes
    for (int i = 0; i < 12; i++) {
        temperature = generateRandomTemperature();
        printf("New Temperature Reading: %.2f °C\n", temperature);
        logTemperature(readings, &count, temperature);
        checkTemperature(temperature);
        sleep(5);  // Delay for 5 seconds
    }

    displayReadings(readings, count);
    printf("======================================\n");
    printf("    Temperature Monitoring Completed   \n");
    printf("======================================\n");
    
    return 0;
}