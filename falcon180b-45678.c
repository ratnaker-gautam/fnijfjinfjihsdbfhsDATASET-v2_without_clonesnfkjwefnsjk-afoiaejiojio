//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SAMPLES 1000
#define SAMPLE_RATE 1 // samples per second

int main() {
    int i, j;
    double temperature[MAX_SAMPLES];
    double current_temperature = 0;
    double sum_temperature = 0;
    double average_temperature = 0;
    double max_temperature = -9999;
    double min_temperature = 9999;
    time_t start_time, end_time;
    double elapsed_time;
    int max_index = 0;
    int min_index = 0;

    srand(time(NULL)); // seed random number generator with current time

    // initialize temperature array with random values
    for (i = 0; i < MAX_SAMPLES; i++) {
        temperature[i] = rand() % 100; // generate random temperature between 0 and 99 degrees Celsius
    }

    // print initial temperature values
    printf("Initial Temperature Values:\n");
    for (i = 0; i < MAX_SAMPLES; i++) {
        printf("%d: %.2f\n", i, temperature[i]);
    }

    // start temperature monitoring loop
    for (i = 0; i < MAX_SAMPLES; i++) {
        time(&start_time); // get current time
        for (j = 0; j < SAMPLE_RATE; j++) {
            current_temperature = temperature[i] + (rand() % 5 - 2); // add random variation to temperature value
            temperature[i] = current_temperature; // update temperature value
            sum_temperature += current_temperature; // add current temperature to sum
            if (current_temperature > max_temperature) {
                max_temperature = current_temperature;
                max_index = i;
            }
            if (current_temperature < min_temperature) {
                min_temperature = current_temperature;
                min_index = i;
            }
        }
        time(&end_time); // get current time
        elapsed_time = difftime(end_time, start_time); // calculate elapsed time in seconds
        if (elapsed_time > 1) { // update average temperature only if at least 1 second has elapsed
            average_temperature = sum_temperature / SAMPLE_RATE;
            printf("%d: %.2f (Average: %.2f, Max: %.2f, Min: %.2f)\n", i, temperature[i], average_temperature, max_temperature, min_temperature);
            sum_temperature = 0; // reset sum for next iteration
        }
    }

    return 0;
}