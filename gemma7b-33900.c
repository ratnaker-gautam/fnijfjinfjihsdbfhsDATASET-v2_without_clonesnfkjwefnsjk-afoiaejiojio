//Gemma-7B DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_READING 10

int main()
{
    int readings[MAX_READING];
    int i, j;
    float average, max_reading, min_reading;

    // Initialize the readings array
    for (i = 0; i < MAX_READING; i++)
    {
        readings[i] = 0;
    }

    // Get the current time
    time_t t = time(NULL);

    // Take MAX_READING readings
    for (i = 0; i < MAX_READING; i++)
    {
        // Simulate a reading
        readings[i] = rand() % 100;

        // Record the reading time
        readings[i] = t;
    }

    // Calculate the average reading
    average = 0;
    for (i = 0; i < MAX_READING; i++)
    {
        average += readings[i];
    }
    average /= MAX_READING;

    // Find the maximum and minimum readings
    max_reading = readings[0];
    min_reading = readings[0];
    for (i = 1; i < MAX_READING; i++)
    {
        if (readings[i] > max_reading)
        {
            max_reading = readings[i];
        }
        if (readings[i] < min_reading)
        {
            min_reading = readings[i];
        }
    }

    // Print the results
    printf("Average reading: %.2f\n", average);
    printf("Maximum reading: %.2f\n", max_reading);
    printf("Minimum reading: %.2f\n", min_reading);

    return 0;
}