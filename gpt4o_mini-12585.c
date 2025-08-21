//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define THRESHOLD_HIGH 75
#define THRESHOLD_LOW 40
#define SAMPLE_SIZE 10

// Function prototypes
void generateTemperatureData(float* data, int size);
void checkTemperature(float* data, int size);
void alertHigh(float temperature);
void alertLow(float temperature);
void printTemperatureData(float* data, int size);

int main() {
    float temperatures[SAMPLE_SIZE];
    
    // Seed random number generator
    srand(time(NULL));
    
    printf("🚨 Temperature Monitoring System 🚨\n");
    printf("Starting to monitor system temperature...\n");
    
    while (1) {
        generateTemperatureData(temperatures, SAMPLE_SIZE);
        
        printf("\nCurrent Temperature Data:\n");
        printTemperatureData(temperatures, SAMPLE_SIZE);
        
        printf("⚠️ Checking for anomalies...\n");
        checkTemperature(temperatures, SAMPLE_SIZE);
        
        printf("Waiting for the next monitoring interval...\n");
        sleep(5); // sleep for 5 seconds
    }

    return 0;
}

void generateTemperatureData(float* data, int size) {
    for (int i = 0; i < size; i++) {
        data[i] = (rand() % 100) + (float)(rand() % 100) / 100; // Generate temperature between 0 and 100
    }
}

void checkTemperature(float* data, int size) {
    for (int i = 0; i < size; i++) {
        if (data[i] > THRESHOLD_HIGH) {
            alertHigh(data[i]);
        } else if (data[i] < THRESHOLD_LOW) {
            alertLow(data[i]);
        }
    }
}

void alertHigh(float temperature) {
    printf("‼️ ALERT: High Temperature Detected! Current: %.2f°F\n", temperature);
}

void alertLow(float temperature) {
    printf("‼️ ALERT: Low Temperature Detected! Current: %.2f°F\n", temperature);
}

void printTemperatureData(float* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("Temperature %d: %.2f°F\n", i + 1, data[i]);
    }
}