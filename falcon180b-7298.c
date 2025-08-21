//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define NUM_TEMP_SENSORS 4
#define TEMP_MIN -50
#define TEMP_MAX 150
#define TEMP_ALARM_THRESHOLD 80

// Function to initialize temperature sensor data
void init_temperature_data(float temp_data[NUM_TEMP_SENSORS]) {
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
        temp_data[i] = 0;
    }
}

// Function to print current temperature data
void print_temperature_data(float temp_data[NUM_TEMP_SENSORS]) {
    printf("Current temperatures:\n");
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
        printf("Sensor %d: %.2f degrees Celsius\n", i+1, temp_data[i]);
    }
}

// Function to check for temperature alarms
void check_temperature_alarms(float temp_data[NUM_TEMP_SENSORS]) {
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
        if (temp_data[i] >= TEMP_ALARM_THRESHOLD) {
            printf("Temperature alarm for sensor %d: %.2f degrees Celsius\n", i+1, temp_data[i]);
        }
    }
}

// Function to update temperature data
void update_temperature_data(float temp_data[NUM_TEMP_SENSORS]) {
    // Simulate temperature changes over time
    for (int i = 0; i < NUM_TEMP_SENSORS; i++) {
        temp_data[i] += (rand() % 10 - 5) / 100.0;
        if (temp_data[i] < TEMP_MIN) {
            temp_data[i] = TEMP_MIN;
        } else if (temp_data[i] > TEMP_MAX) {
            temp_data[i] = TEMP_MAX;
        }
    }
}

// Function to run the temperature monitor
void run_temperature_monitor(float temp_data[NUM_TEMP_SENSORS]) {
    while (1) {
        init_temperature_data(temp_data);
        print_temperature_data(temp_data);
        check_temperature_alarms(temp_data);
        update_temperature_data(temp_data);
        sleep(1);
    }
}

int main() {
    float temp_data[NUM_TEMP_SENSORS];
    run_temperature_monitor(temp_data);
    return 0;
}