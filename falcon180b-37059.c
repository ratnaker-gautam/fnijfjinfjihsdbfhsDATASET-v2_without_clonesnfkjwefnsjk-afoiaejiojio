//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MIN_TEMP -273.15 // Celsius
#define MAX_TEMP 1000.0 // Celsius
#define TEMP_STEP 0.1 // Celsius
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP) / TEMP_STEP

#define NUM_SAMPLES 1000 // Number of temperature samples to take
#define SAMPLE_INTERVAL 1 // Seconds between each temperature sample

int main()
{
    double temp = MIN_TEMP; // Start at minimum temperature
    int sample_count = 0; // Number of temperature samples taken
    time_t start_time, end_time; // Time variables for calculating sample rate

    srand(time(NULL)); // Seed random number generator with current time

    printf("Starting temperature monitoring...\n");

    time(&start_time); // Start timer

    while (sample_count < NUM_SAMPLES) // Take NUM_SAMPLES temperature samples
    {
        temp += TEMP_STEP; // Increase temperature by TEMP_STEP each sample

        if (temp > MAX_TEMP) // If temperature exceeds maximum, wrap around to minimum
        {
            temp = MIN_TEMP;
        }

        printf("Current temperature: %.2f°C\n", temp); // Display current temperature

        sample_count++; // Increment sample count

        time(&end_time); // Get current time

        if (difftime(end_time, start_time) >= SAMPLE_INTERVAL) // Check if enough time has passed for next sample
        {
            start_time = end_time; // Reset start time for next sample interval
        }

        usleep(1000000 / SAMPLE_INTERVAL); // Sleep for SAMPLE_INTERVAL seconds
    }

    printf("Temperature monitoring complete.\n");

    return 0;
}