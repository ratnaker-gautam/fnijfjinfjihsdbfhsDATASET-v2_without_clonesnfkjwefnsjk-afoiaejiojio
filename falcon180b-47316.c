//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_SAMPLES 100
#define TEMP_THRESHOLD 10 // Temperature threshold for alert

// Struct to hold temperature data
typedef struct {
    double temperature;
    time_t timestamp;
} TemperatureData;

// Function prototypes
void readTemperatures(TemperatureData* tempData, int* numTemperatures);
void printTemperatureData(TemperatureData* tempData, int numTemperatures);
int isTemperatureAlert(TemperatureData* tempData, int numTemperatures);

int main() {
    TemperatureData tempData[MAX_TEMP_SAMPLES];
    int numTemperatures = 0;

    // Initialize random seed
    srand(time(NULL));

    // Read temperatures from sensor
    readTemperatures(tempData, &numTemperatures);

    // Print temperature data
    printf("Temperature Data:\n");
    printTemperatureData(tempData, numTemperatures);

    // Check for temperature alert
    if (isTemperatureAlert(tempData, numTemperatures)) {
        printf("\n\nTemperature Alert: Temperature has exceeded threshold of %d degrees!\n", TEMP_THRESHOLD);
    }

    return 0;
}

// Function to read temperatures from sensor and store in array
void readTemperatures(TemperatureData* tempData, int* numTemperatures) {
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        tempData[i].temperature = rand() % 100; // Simulate random temperature readings
        tempData[i].timestamp = time(NULL);
        if (*numTemperatures < MAX_TEMP_SAMPLES) {
            (*numTemperatures)++;
        }
    }
}

// Function to print temperature data
void printTemperatureData(TemperatureData* tempData, int numTemperatures) {
    for (int i = 0; i < numTemperatures; i++) {
        printf("Sample %d: Temperature = %.2f degrees, Timestamp = %s\n", i+1, tempData[i].temperature, ctime(&tempData[i].timestamp));
    }
}

// Function to check if temperature alert should be triggered
int isTemperatureAlert(TemperatureData* tempData, int numTemperatures) {
    for (int i = 0; i < numTemperatures; i++) {
        if (tempData[i].temperature >= TEMP_THRESHOLD) {
            return TRUE;
        }
    }
    return FALSE;
}