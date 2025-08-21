//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SAMPLES 100
#define TEMP_THRESHOLD 30.0

typedef struct {
    float temperatures[MAX_SAMPLES];
    int count;
} TemperatureData;

void initTemperatureData(TemperatureData *data) {
    data->count = 0;
}

void recordTemperature(TemperatureData *data, float newTemperature) {
    if (data->count < MAX_SAMPLES) {
        data->temperatures[data->count] = newTemperature;
        data->count++;
    } else {
        printf("Temperature data storage is full!\n");
    }
}

void displayTemperatures(const TemperatureData *data) {
    printf("Recorded Temperatures:\n");
    for (int i = 0; i < data->count; i++) {
        printf("%.2f ", data->temperatures[i]);
    }
    printf("\n");
}

float calculateAverage(const TemperatureData *data) {
    if (data->count == 0) return 0.0;

    float sum = 0.0;
    for (int i = 0; i < data->count; i++) {
        sum += data->temperatures[i];
    }
    return sum / data->count;
}

void checkTemperature(const TemperatureData *data) {
    for (int i = 0; i < data->count; i++) {
        if (data->temperatures[i] > TEMP_THRESHOLD) {
            printf("Warning: Temperature %.2f exceeds threshold!\n", data->temperatures[i]);
        }
    }
}

float getCurrentTemperature() {
    // Simulate getting the current temperature
    return (rand() % 50) + (rand() % 100) / 100.0; // Random temperature between 0 and 50
}

void monitorTemperature() {
    TemperatureData temperatureData;
    initTemperatureData(&temperatureData);
    
    srand(time(NULL));
    
    for (int i = 0; i < MAX_SAMPLES; i++) {
        float currentTemp = getCurrentTemperature();
        recordTemperature(&temperatureData, currentTemp);
        printf("Sample %d: Current Temperature: %.2f\n", i + 1, currentTemp);
        
        sleep(1); // Simulate a delay for reading temperatures
    }
    
    displayTemperatures(&temperatureData);
    printf("Average Temperature: %.2f\n", calculateAverage(&temperatureData));
    checkTemperature(&temperatureData);
}

int main() {
    printf("Temperature Monitoring System\n");
    monitorTemperature();
    return 0;
}