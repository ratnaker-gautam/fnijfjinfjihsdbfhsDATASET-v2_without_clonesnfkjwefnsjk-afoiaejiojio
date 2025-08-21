//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 10
#define THRESHOLD 75.0

typedef struct {
    char name[30];
    float temperature;
} Sensor;

void initializeSensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(sensors[i].name, sizeof(sensors[i].name), "Sensor %d", i+1);
        sensors[i].temperature = 0.0;
    }
}

void simulateTemperature(Sensor *sensor) {
    // Simulate a random temperature between 60 and 100
    sensor->temperature = 60.0 + (rand() % 41) + ((rand() % 100) / 100.0);
}

void displayTemperatures(Sensor sensors[], int count) {
    printf("\nCurrent Temperatures:\n");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %.2f °C\n", sensors[i].name, sensors[i].temperature);
    }
    printf("---------------------\n");
}

void checkThreshold(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > THRESHOLD) {
            printf("ALERT: %s has exceeded the threshold! Current temperature: %.2f °C\n", sensors[i].name, sensors[i].temperature);
        }
    }
}

void logToFile(Sensor sensors[], int count) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now = time(NULL);
    fprintf(file, "Log Time: %s", ctime(&now));
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s: %.2f °C\n", sensors[i].name, sensors[i].temperature);
    }
    fprintf(file, "\n");
    fclose(file);
}

int main() {
    Sensor sensors[MAX_SENSORS];
    int numSensors = 5;

    srand(time(NULL));
    initializeSensors(sensors, numSensors);

    while (1) {
        for (int i = 0; i < numSensors; i++) {
            simulateTemperature(&sensors[i]);
        }

        displayTemperatures(sensors, numSensors);
        checkThreshold(sensors, numSensors);
        logToFile(sensors, numSensors);
        
        sleep(5); // Sleep for 5 seconds before next reading
    }

    return 0;
}