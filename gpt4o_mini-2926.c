//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define CRITICAL_TEMP 75 // Critical temperature threshold
#define SAFE_TEMP 60     // Safe temperature threshold
#define TEMP_LOG_FILE "temperature_log.txt"

void logTemperature(float temperature) {
    FILE *file = fopen(TEMP_LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Recorded Temperature: %.2f°C\n", temperature);
    fclose(file);
}

void alertSurvivors(float temperature) {
    printf("ALERT: Temperature has reached %.2f°C! Seek shelter immediately!\n", temperature);
    // Additional alerting mechanisms can be added here
}

float readTemperatureSensor() {
    // Simulating temperature sensor with random values
    return (rand() % 101); // Random temperature between 0°C and 100°C
}

void displayTemperature(float temperature) {
    printf("Current Temperature: %.2f°C\n", temperature);
}

void survivalMode(float temperature) {
    if (temperature >= CRITICAL_TEMP) {
        alertSurvivors(temperature);
    } else if (temperature >= SAFE_TEMP) {
        printf("Caution: Temperature at %.2f°C. Stay alert!\n", temperature);
    } else {
        printf("All clear. Temperature at a safe level: %.2f°C\n", temperature);
    }
}

void apocalypseMode() {
    printf("Welcome to the Temperature Monitor - Post-Apocalyptic Edition\n");
    printf("In this desolate world, survival depends on knowledge of the environment.\n");
    printf("Monitoring temperature to ensure survival...\n");
    sleep(2); // Pause to build tension

    srand(time(NULL)); // Seed random number generator

    while (1) {
        float currentTemp = readTemperatureSensor();
        displayTemperature(currentTemp);
        logTemperature(currentTemp);
        survivalMode(currentTemp);
        
        // Sleep before reading the temperature again
        sleep(5);
    }
}

int main() {
    apocalypseMode();
    return 0; // Unreachable code as the while loop runs indefinitely
}