//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 1000

int main() {
    double temp_samples[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    int i;
    time_t start_time, end_time;
    double elapsed_time;
    double avg_temp;
    double max_temp, min_temp;

    srand(time(NULL));

    // Initialize temperature samples with random values between 20 and 40 degrees Celsius
    for (i = 0; i < MAX_TEMP_SAMPLES; i++) {
        temp_samples[i] = 20 + rand() % 21;
    }

    start_time = time(NULL);

    // Simulate temperature sensor readings every second
    for (i = 0; i < MAX_TEMP_SAMPLES; i++) {
        sleep(1);
        temp_samples[i] = 20 + rand() % 21;
        num_samples++;
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    // Calculate average, maximum, and minimum temperatures
    avg_temp = 0.0;
    max_temp = temp_samples[0];
    min_temp = temp_samples[0];

    for (i = 0; i < num_samples; i++) {
        avg_temp += temp_samples[i];
        if (temp_samples[i] > max_temp) {
            max_temp = temp_samples[i];
        }
        if (temp_samples[i] < min_temp) {
            min_temp = temp_samples[i];
        }
    }

    avg_temp /= num_samples;

    printf("Temperature monitor results:\n");
    printf("-----------------------------\n");
    printf("Elapsed time: %.2f seconds\n", elapsed_time);
    printf("Average temperature: %.2f degrees Celsius\n", avg_temp);
    printf("Maximum temperature: %.2f degrees Celsius\n", max_temp);
    printf("Minimum temperature: %.2f degrees Celsius\n", min_temp);

    return 0;
}