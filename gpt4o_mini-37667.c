//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SAMPLES 100
#define THRESHOLD_HIGH 75
#define THRESHOLD_LOW 15

// Structure to hold temperature data
typedef struct {
    double readings[MAX_SAMPLES];
    int count;
} TemperatureData;

// Function prototypes
void initialize_data(TemperatureData *data);
void record_temperature(TemperatureData *data);
void analyze_temperature(TemperatureData *data);
void print_summary(TemperatureData *data);
double calculate_average(TemperatureData *data);
void display_temperatures(TemperatureData *data);
void check_thresholds(double temperature);

int main() {
    TemperatureData data;
    initialize_data(&data);

    for (int i = 0; i < MAX_SAMPLES; i++) {
        record_temperature(&data);
        sleep(1); // Simulate delay for temperature reading
    }

    analyze_temperature(&data);
    print_summary(&data);

    return 0;
}

// Function to initialize temperature data
void initialize_data(TemperatureData *data) {
    data->count = 0;
    printf("Temperature monitoring initialized.\n");
}

// Function to record temperature (simulating sensor input)
void record_temperature(TemperatureData *data) {
    double simulated_temperature = (rand() % 120); // Simulated temperature between 0 and 119
    if (data->count < MAX_SAMPLES) {
        data->readings[data->count] = simulated_temperature;
        check_thresholds(simulated_temperature);
        data->count++;
    } else {
        printf("Maximum samples reached. Unable to record more temperatures.\n");
    }
}

// Function to analyze the recorded temperatures
void analyze_temperature(TemperatureData *data) {
    printf("Analyzing recorded temperatures...\n");
    printf("-----------------------------------\n");
    display_temperatures(data);
}

// Function to calculate and return the average temperature
double calculate_average(TemperatureData *data) {
    double sum = 0.0;
    for (int i = 0; i < data->count; i++) {
        sum += data->readings[i];
    }
    return sum / data->count;
}

// Function to display all temperature readings
void display_temperatures(TemperatureData *data) {
    for (int i = 0; i < data->count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, data->readings[i]);
    }
}

// Function to check if temperature exceeds thresholds
void check_thresholds(double temperature) {
    if (temperature >= THRESHOLD_HIGH) {
        printf("Warning: High temperature alert! %.2f°C exceeds %.d°C\n", temperature, THRESHOLD_HIGH);
    } else if (temperature <= THRESHOLD_LOW) {
        printf("Warning: Low temperature alert! %.2f°C below %.d°C\n", temperature, THRESHOLD_LOW);
    }
}

// Function to print summary statistics
void print_summary(TemperatureData *data) {
    printf("-----------------------------------\n");
    printf("Temperature Monitoring Summary:\n");
    printf("Total Readings: %d\n", data->count);
    printf("Average Temperature: %.2f°C\n", calculate_average(data));
    printf("-----------------------------------\n");
}