//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define THRESHOLD_COUNT 2

typedef struct {
    int id;
    float temperature;
    float lowThreshold;
    float highThreshold;
} Sensor;

Sensor sensors[MAX_SENSORS];

void initializeSensors() {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].lowThreshold = 10.0f;  // Example low threshold
        sensors[i].highThreshold = 30.0f; // Example high threshold
        sensors[i].temperature = 0.0f;
    }
}

float getRandomTemperature() {
    return (float)(rand() % 451) / 10.0f; // Temperature from 0.0 to 45.0
}

void readTemperatures() {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].temperature = getRandomTemperature();
    }
}

void checkThresholds() {
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].temperature < sensors[i].lowThreshold) {
            printf("Sensor %d: Low temperature alert! Current: %.2f, Threshold: %.2f\n", 
                    sensors[i].id, sensors[i].temperature, sensors[i].lowThreshold);
        } 
        else if (sensors[i].temperature > sensors[i].highThreshold) {
            printf("Sensor %d: High temperature alert! Current: %.2f, Threshold: %.2f\n", 
                    sensors[i].id, sensors[i].temperature, sensors[i].highThreshold);
        } 
        else {
            printf("Sensor %d: Temperature is normal. Current: %.2f\n", 
                    sensors[i].id, sensors[i].temperature);
        }
    }
}

void displaySensorData() {
    printf("\nSensor Data:\n");
    for (int i = 0; i < MAX_SENSORS; i++) {
        printf("Sensor ID: %d, Temperature: %.2f | Low Threshold: %.2f | High Threshold: %.2f\n",
               sensors[i].id, sensors[i].temperature, sensors[i].lowThreshold, sensors[i].highThreshold);
    }
}

void configureThresholds() {
    for (int i = 0; i < MAX_SENSORS; i++) {
        printf("Configure thresholds for Sensor %d:\n", sensors[i].id);
        printf("Enter low threshold: ");
        scanf("%f", &sensors[i].lowThreshold);
        printf("Enter high threshold: ");
        scanf("%f", &sensors[i].highThreshold);
    }
}

int main() {
    srand(time(NULL));
    initializeSensors();

    int choice;
    while (1) {
        printf("\nTemperature Monitor Menu:\n");
        printf("1. Read Temperatures\n");
        printf("2. Configure Thresholds\n");
        printf("3. Display Sensor Data\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                readTemperatures();
                checkThresholds();
                break;
            case 2:
                configureThresholds();
                break;
            case 3:
                displaySensorData();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter again.\n");
        }
    }
    return 0;
}