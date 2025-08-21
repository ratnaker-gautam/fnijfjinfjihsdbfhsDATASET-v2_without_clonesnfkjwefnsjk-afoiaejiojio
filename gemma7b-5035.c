//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Traffic light controller
    int traffic_light_controller()
    {
        // Randomly select a traffic light to turn on
        int rand_light = rand() % 3;

        // Turn on the selected traffic light
        switch (rand_light)
        {
            case 0:
                printf("North bound traffic light is red.\n");
                break;
            case 1:
                printf("East bound traffic light is red.\n");
                break;
            case 2:
                printf("South bound traffic light is red.\n");
                break;
        }

        // Wait for a random amount of time
        int wait_time = rand() % 5 + 1;

        // Turn off the selected traffic light
        switch (rand_light)
        {
            case 0:
                printf("North bound traffic light is green.\n");
                break;
            case 1:
                printf("East bound traffic light is green.\n");
                break;
            case 2:
                printf("South bound traffic light is green.\n");
                break;
        }

        // Wait for the random amount of time
        sleep(wait_time);

        return 0;
    }

    // Run the traffic light controller
    traffic_light_controller();

    return 0;
}