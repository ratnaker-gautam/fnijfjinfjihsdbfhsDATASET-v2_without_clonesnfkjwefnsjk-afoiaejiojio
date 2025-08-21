//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define MAX_READINGS 100
#define THRESHOLD 25.0
#define ABSOLUTE_ZERO -273.15

typedef struct {
    double temperatures[MAX_READINGS];
    int count;
} TemperatureData;

// Function to initialize the temperature data
void initTemperatureData(TemperatureData* data) {
    data->count = 0;
}

// Function to add a temperature reading
void addTemperatureReading(TemperatureData* data, double reading) {
    if (data->count < MAX_READINGS) {
        data->temperatures[data->count] = reading;
        data->count++;
    } else {
        printf("Warning: Maximum readings reached. First reading is dropped.\n");
        for (int i = 0; i < MAX_READINGS - 1; i++) {
            data->temperatures[i] = data->temperatures[i + 1];
        }
        data->temperatures[MAX_READINGS - 1] = reading;
    }
}

// Function to calculate the average temperature
double calculateAverage(TemperatureData* data) {
    double sum = 0.0;
    for (int i = 0; i < data->count; i++) {
        sum += data->temperatures[i];
    }
    return data->count ? sum / data->count : 0;
}

// Function to find the maximum temperature
double findMaximum(TemperatureData* data) {
    double max = ABSOLUTE_ZERO;
    for (int i = 0; i < data->count; i++) {
        if (data->temperatures[i] > max) {
            max = data->temperatures[i];
        }
    }
    return max;
}

// Function to find the minimum temperature
double findMinimum(TemperatureData* data) {
    double min = INFINITY;
    for (int i = 0; i < data->count; i++) {
        if (data->temperatures[i] < min) {
            min = data->temperatures[i];
        }
    }
    return min;
}

// Function to simulate temperature readings
double simulateTemperature() {
    return (rand() % 5000)/100.0 - 20.0; // Simulating temperature from -20 to 30 degrees Celsius
}

// Function to display temperature statistics
void displayStatistics(TemperatureData* data) {
    if (data->count > 0) {
        printf("Total Readings: %d\n", data->count);
        printf("Average Temperature: %.2f °C\n", calculateAverage(data));
        printf("Max Temperature: %.2f °C\n", findMaximum(data));
        printf("Min Temperature: %.2f °C\n", findMinimum(data));
    } else {
        printf("No temperature readings to display.\n");
    }
}

// Function to check if temperature exceeds threshold
void checkThreshold(double temperature) {
    if (temperature > THRESHOLD) {
        printf("Alert! Temperature has exceeded the threshold of %.2f °C! Current: %.2f °C\n", THRESHOLD, temperature);
    }
}

// Main function to simulate the temperature monitoring system
int main() {
    TemperatureData data;
    initTemperatureData(&data);
    
    printf("Temperature Monitoring System Initiated...\n");
    while (1) {
        double newReading = simulateTemperature();
        printf("New Temperature Reading: %.2f °C\n", newReading);
        
        addTemperatureReading(&data, newReading);
        checkThreshold(newReading);
        
        displayStatistics(&data);
        sleep(5); // Delay for 5 seconds before the next reading
    }
    
    return 0;
}