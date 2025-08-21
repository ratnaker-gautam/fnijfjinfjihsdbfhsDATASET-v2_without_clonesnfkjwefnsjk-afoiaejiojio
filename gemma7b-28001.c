//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t;
    int hr, min, sec, hr_diff, min_diff, sec_diff;
    float steps, distance, heart_rate;

    // Initialize variables
    steps = 0;
    distance = 0.0f;
    heart_rate = 0.0f;

    // Get the current time
    t = time(NULL);
    hr = t / 3600;
    min = (t % 3600) / 60;
    sec = t % 60;

    // Calculate the time difference
    hr_diff = 0;
    min_diff = 0;
    sec_diff = 0;

    // If the user has entered the time difference, calculate the time difference
    if (hr_diff && min_diff && sec_diff)
    {
        hr_diff = hr_diff * 3600;
        min_diff = min_diff * 60;
        sec_diff = sec_diff * 1;

        t = time(NULL) - hr_diff - min_diff - sec_diff;
        hr = t / 3600;
        min = (t % 3600) / 60;
        sec = t % 60;
    }

    // Calculate the number of steps and distance traveled
    steps = steps * 1000;
    distance = distance * 1609.34;

    // Calculate the heart rate
    heart_rate = heart_rate * 220;

    // Display the results
    printf("Time: %d:%d:%d", hr, min, sec);
    printf("\nSteps taken: %d", steps);
    printf("\nDistance traveled: %.2f miles", distance);
    printf("\nHeart rate: %.2f bpm", heart_rate);

    return 0;
}