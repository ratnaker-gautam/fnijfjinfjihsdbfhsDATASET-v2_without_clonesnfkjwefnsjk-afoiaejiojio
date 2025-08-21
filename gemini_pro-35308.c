//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#define RANGE 100
#define MAX_BUF_SIZE 100
#define DELAY_BETWEEN_MEASUREMENTS 1000 // in milliseconds

typedef struct {
    int min;
    int max;
    float avg;
    int count;
} temperature_stats;

typedef struct {
    char *name;
    int (*get_temperature)(char *);
} sensor;

int get_temperature_sensor1(char *name) {
    // Generate random temperature between 0 and RANGE
    return rand() % RANGE;
}

int get_temperature_sensor2(char *name) {
    // Generate random temperature between -RANGE and RANGE
    return (rand() % (RANGE * 2)) - RANGE;
}

// Get the temperature from a specific sensor
int get_temperature(sensor *sensor) {
    return sensor->get_temperature(sensor->name);
}

temperature_stats calc_stats(int *temperatures, int count) {
    temperature_stats stats = {0};
    if (count > 0) {
        stats.min = temperatures[0];
        stats.max = temperatures[0];
        stats.avg = temperatures[0];
        stats.count = 1;
        for (int i = 1; i < count; i++) {
            // Update the min
            if (temperatures[i] < stats.min) {
                stats.min = temperatures[i];
            }
            // Update the max
            if (temperatures[i] > stats.max) {
                stats.max = temperatures[i];
            }
            // Update the avg
            stats.avg = (stats.avg * stats.count + temperatures[i]) / (stats.count + 1);
            stats.count++;
        }
    }
    return stats;
}

void print_stats(temperature_stats *stats) {
    printf("Min: %d\n", stats->min);
    printf("Max: %d\n", stats->max);
    printf("Avg: %.2f\n", stats->avg);
    printf("Count: %d\n", stats->count);
}

int main() {
    srand(time(NULL));

    // Create the sensors
    sensor sensor1 = {"Sensor 1", get_temperature_sensor1};
    sensor sensor2 = {"Sensor 2", get_temperature_sensor2};

    // Get the temperatures from the sensors
    int sensor1_temperatures[MAX_BUF_SIZE];
    for (int i = 0; i < MAX_BUF_SIZE; i++) {
        sensor1_temperatures[i] = get_temperature(&sensor1);
        usleep(DELAY_BETWEEN_MEASUREMENTS * 1000); // convert to microseconds
    }

    int sensor2_temperatures[MAX_BUF_SIZE];
    for (int i = 0; i < MAX_BUF_SIZE; i++) {
        sensor2_temperatures[i] = get_temperature(&sensor2);
        usleep(DELAY_BETWEEN_MEASUREMENTS * 1000); // convert to microseconds
    }

    // Calculate the stats for the sensors
    temperature_stats sensor1_stats = calc_stats(sensor1_temperatures, MAX_BUF_SIZE);
    temperature_stats sensor2_stats = calc_stats(sensor2_temperatures, MAX_BUF_SIZE);

    // Print the stats
    printf("Sensor 1:\n");
    print_stats(&sensor1_stats);
    printf("\nSensor 2:\n");
    print_stats(&sensor2_stats);

    return 0;
}