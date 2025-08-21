//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{

    // Traffic light controller
    int traffic_light_controller()
    {
        // Initialize traffic light status
        int red = 0, yellow = 1, green = 0;

        // Randomly switch traffic lights
        srand(time(NULL));
        int rand_num = rand() % 3;

        // Red light is on for 5 seconds
        if (rand_num == 0)
        {
            red = 1;
            yellow = 0;
            green = 0;
            sleep(5);
        }

        // Yellow light is on for 2 seconds
        else if (rand_num == 1)
        {
            red = 0;
            yellow = 1;
            green = 0;
            sleep(2);
        }

        // Green light is on for 3 seconds
        else if (rand_num == 2)
        {
            red = 0;
            yellow = 0;
            green = 1;
            sleep(3);
        }

        // Return traffic light status
        return red, yellow, green;
    }

    // Print traffic light status
    int red, yellow, green = traffic_light_controller();
    printf("Red: %d, Yellow: %d, Green: %d\n", red, yellow, green);

    return 0;
}