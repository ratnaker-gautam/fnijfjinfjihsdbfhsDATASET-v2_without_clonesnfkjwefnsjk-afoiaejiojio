//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159

int main() {
    int i, j;
    double x, y, z, t;
    double temperature[200];
    double max_temperature, min_temperature;
    double sum_temperature = 0.0;

    // Initialize temperature array
    for (i = 0; i < 200; i++) {
        temperature[i] = 0.0;
    }

    // Read in temperature data
    printf("Enter temperature data:\n");
    for (i = 0; i < 200; i++) {
        scanf("%lf", &temperature[i]);
    }

    // Calculate max and min temperatures
    max_temperature = temperature[0];
    min_temperature = temperature[0];
    for (i = 1; i < 200; i++) {
        if (temperature[i] > max_temperature) {
            max_temperature = temperature[i];
        }
        if (temperature[i] < min_temperature) {
            min_temperature = temperature[i];
        }
    }

    // Calculate average temperature
    for (i = 0; i < 200; i++) {
        sum_temperature += temperature[i];
    }
    double average_temperature = sum_temperature / 200.0;

    // Calculate standard deviation
    double sum_squared_temperature = 0.0;
    for (i = 0; i < 200; i++) {
        sum_squared_temperature += pow(temperature[i] - average_temperature, 2.0);
    }
    double variance = sum_squared_temperature / 200.0;
    double standard_deviation = sqrt(variance);

    // Output results
    printf("Max temperature: %lf\n", max_temperature);
    printf("Min temperature: %lf\n", min_temperature);
    printf("Average temperature: %lf\n", average_temperature);
    printf("Standard deviation: %lf\n", standard_deviation);

    return 0;
}