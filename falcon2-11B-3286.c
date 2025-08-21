//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int red = 0;
    int yellow = 0;
    int green = 0;
    int cycle_time = 60; // 60 seconds
    int wait_time = 10; // 10 seconds
    int state;

    while (1)
    {
        // Red light
        printf("Red light\n");
        state = red;

        // Wait for cycle_time
        for (int i = 0; i < cycle_time; i++)
        {
            // Do nothing
            printf(".");
            fflush(stdout);
            sleep(1);
        }

        // Yellow light
        printf("Yellow light\n");
        state = yellow;

        // Wait for wait_time
        for (int i = 0; i < wait_time; i++)
        {
            // Do nothing
            printf(".");
            fflush(stdout);
            sleep(1);
        }

        // Green light
        printf("Green light\n");
        state = green;

        // Wait for cycle_time
        for (int i = 0; i < cycle_time; i++)
        {
            // Do nothing
            printf(".");
            fflush(stdout);
            sleep(1);
        }
    }

    return 0;
}