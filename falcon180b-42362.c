//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_TEMP_SAMPLES 100
#define TEMP_SAMPLE_INTERVAL 1 // in seconds

// Function to read temperature from sensor
double read_temp() {
    return 25.0; // Replace this with your sensor reading code
}

int main() {
    int num_samples = 0;
    double temp_samples[MAX_TEMP_SAMPLES];
    double min_temp = 100.0;
    double max_temp = 0.0;
    double avg_temp = 0.0;
    time_t start_time, end_time;

    // Initialize seed for random number generator
    srand(time(NULL));

    // Loop to take temperature samples
    while (num_samples < MAX_TEMP_SAMPLES) {
        // Read temperature from sensor
        double temp = read_temp();

        // Add temperature to array
        temp_samples[num_samples] = temp;

        // Update min and max temperatures
        if (temp < min_temp) {
            min_temp = temp;
        }
        if (temp > max_temp) {
            max_temp = temp;
        }

        // Increment number of samples
        num_samples++;

        // Wait for next sample interval
        time(&end_time);
        while (difftime(end_time, start_time) < TEMP_SAMPLE_INTERVAL) {
            time(&end_time);
        }
        start_time = end_time;
    }

    // Calculate average temperature
    for (int i = 0; i < num_samples; i++) {
        avg_temp += temp_samples[i];
    }
    avg_temp /= num_samples;

    // Print results
    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Average temperature: %.2f\n", avg_temp);

    return 0;
}