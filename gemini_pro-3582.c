//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: optimized
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 5
#define MAX_TEMP 100
#define MIN_TEMP -50

int main() {
    int temps[NUM_SENSORS];
    int i;
    srand(time(NULL));

    // Generate random temperatures for each sensor
    for (i = 0; i < NUM_SENSORS; i++) {
        temps[i] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    }

    // Print the temperature readings
    printf("Temperature Readings:\n");
    for (i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor %d: %d degrees Celsius\n", i + 1, temps[i]);
    }

    // Find the average temperature
    int average_temp = 0;
    for (i = 0; i < NUM_SENSORS; i++) {
        average_temp += temps[i];
    }
    average_temp /= NUM_SENSORS;

    // Print the average temperature
    printf("Average Temperature: %d degrees Celsius\n", average_temp);

    // Find the highest temperature
    int max_temp = temps[0];
    for (i = 1; i < NUM_SENSORS; i++) {
        if (temps[i] > max_temp) {
            max_temp = temps[i];
        }
    }

    // Print the highest temperature
    printf("Highest Temperature: %d degrees Celsius\n", max_temp);

    // Find the lowest temperature
    int min_temp = temps[0];
    for (i = 1; i < NUM_SENSORS; i++) {
        if (temps[i] < min_temp) {
            min_temp = temps[i];
        }
    }

    // Print the lowest temperature
    printf("Lowest Temperature: %d degrees Celsius\n", min_temp);

    return 0;
}