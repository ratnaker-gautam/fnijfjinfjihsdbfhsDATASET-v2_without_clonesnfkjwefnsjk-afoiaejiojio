//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 10
#define SAMPLE_INTERVAL 1 // in seconds

int main() {
    double temperatures[NUM_SAMPLES];
    int i;
    time_t start_time;

    srand(time(NULL));

    // Initialize temperatures to random values between 60 and 80 degrees Fahrenheit
    for (i = 0; i < NUM_SAMPLES; i++) {
        temperatures[i] = (double) rand() / RAND_MAX * 20 + 60;
    }

    printf("Starting temperature monitor...\n");
    fflush(stdout);

    start_time = time(NULL);

    while (1) {
        sleep(SAMPLE_INTERVAL);

        for (i = 0; i < NUM_SAMPLES; i++) {
            temperatures[i] += (double) rand() / RAND_MAX * 2 - 1; // Add random noise to simulate temperature fluctuations
            if (temperatures[i] < 50 || temperatures[i] > 90) { // Check for extreme temperatures
                printf("Warning: Temperature %d is outside the safe range (50-90 degrees F)!\n", i+1);
            }
        }

        printf("Current temperatures:\n");
        for (i = 0; i < NUM_SAMPLES; i++) {
            printf("Sample %d: %.2f degrees F\n", i+1, temperatures[i]);
        }

        if (difftime(time(NULL), start_time) > 60) { // Print average temperature every minute
            double avg_temp = 0;
            for (i = 0; i < NUM_SAMPLES; i++) {
                avg_temp += temperatures[i];
            }
            avg_temp /= NUM_SAMPLES;
            printf("Average temperature over the last minute: %.2f degrees F\n", avg_temp);
            fflush(stdout);
            start_time = time(NULL);
        }
    }

    return 0;
}