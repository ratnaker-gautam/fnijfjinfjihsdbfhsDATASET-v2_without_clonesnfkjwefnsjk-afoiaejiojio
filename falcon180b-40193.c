//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE_SAMPLES 100
#define TEMPERATURE_THRESHOLD 50

int main() {
    int temperature_samples[MAX_TEMPERATURE_SAMPLES];
    int temperature_index = 0;
    int current_temperature = 0;
    time_t start_time = 0;
    time_t end_time = 0;
    int total_time = 0;
    int average_temperature = 0;
    int temperature_count = 0;
    int temperature_threshold_exceeded = 0;
    int temperature_threshold_exceed_count = 0;

    printf("Welcome to the Temperature Monitor!\n");
    printf("This program will monitor the temperature every second and display the average temperature over the last 10 minutes.\n");

    // Get current time
    start_time = time(NULL);

    // Initialize temperature array
    for (int i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
        temperature_samples[i] = 0;
    }

    while (1) {
        // Get current temperature
        current_temperature = rand() % 100;

        // Check if temperature exceeds threshold
        if (current_temperature > TEMPERATURE_THRESHOLD) {
            temperature_threshold_exceeded = 1;
            temperature_threshold_exceed_count++;
        } else {
            temperature_threshold_exceeded = 0;
        }

        // Add current temperature to array
        temperature_samples[temperature_index] = current_temperature;
        temperature_index++;

        // Check if array is full
        if (temperature_index == MAX_TEMPERATURE_SAMPLES) {
            temperature_index = 0;
        }

        // Check if 10 minutes have passed
        if (difftime(time(NULL), start_time) >= 600) {
            total_time = 0;
            start_time = time(NULL);
        }

        // Calculate average temperature
        if (temperature_count >= 10) {
            for (int i = 0; i < MAX_TEMPERATURE_SAMPLES; i++) {
                total_time += temperature_samples[i];
            }
            average_temperature = total_time / 10;
            printf("\nAverage temperature over the last 10 minutes: %d degrees\n", average_temperature);
            temperature_count = 0;
        } else {
            temperature_count++;
        }

        // Check if program should exit
        if (current_temperature == -1) {
            printf("\nProgram exiting...\n");
            break;
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}