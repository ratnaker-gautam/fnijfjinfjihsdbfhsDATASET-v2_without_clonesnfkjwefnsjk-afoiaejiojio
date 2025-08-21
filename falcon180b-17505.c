//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159
#define NUM_SAMPLES 100
#define TIME_INTERVAL 1.0
#define THRESHOLD 5.0

double temperature_array[NUM_SAMPLES];
int sample_count = 0;
double sum_of_squares = 0.0;
double average_temperature = 0.0;
double standard_deviation = 0.0;
double threshold_temperature = THRESHOLD;

void calculate_average_temperature(void) {
    double sum = 0.0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum += temperature_array[i];
    }

    average_temperature = sum / NUM_SAMPLES;
}

void calculate_standard_deviation(void) {
    double variance_sum = 0.0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        variance_sum += pow(temperature_array[i] - average_temperature, 2);
    }

    standard_deviation = sqrt(variance_sum / NUM_SAMPLES);
}

void check_temperature_threshold(void) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        if (temperature_array[i] > threshold_temperature) {
            printf("WARNING: Temperature at %d seconds exceeds threshold of %lf degrees Celsius!\n", i+1, threshold_temperature);
        }
    }
}

int main(void) {
    double temperature;

    printf("Enter temperature readings (in Celsius) at 1-second intervals:\n");

    for (int i = 0; i < NUM_SAMPLES; i++) {
        if (scanf("%lf", &temperature)!= 1) {
            printf("Invalid input. Exiting program.\n");
            exit(1);
        }

        temperature_array[i] = temperature;
        sum_of_squares += pow(temperature, 2);

        if (++sample_count == NUM_SAMPLES) {
            calculate_average_temperature();
            calculate_standard_deviation();
            check_temperature_threshold();

            printf("Average temperature: %lf degrees Celsius\n", average_temperature);
            printf("Standard deviation: %lf degrees Celsius\n", standard_deviation);

            exit(0);
        }
    }

    return 0;
}