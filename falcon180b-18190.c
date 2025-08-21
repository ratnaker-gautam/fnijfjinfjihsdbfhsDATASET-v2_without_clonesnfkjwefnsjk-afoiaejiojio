//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main()
{
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int cycle_time = 30; // in seconds
    int current_cycle_time = 0;
    int pedestrian_cycle_time = 10; // in seconds
    int current_pedestrian_cycle_time = 0;

    printf("Traffic light controller started\n");

    while(1)
    {
        current_cycle_time++;
        if(current_cycle_time == cycle_time)
        {
            current_cycle_time = 0;
            current_light++;
            if(current_light == GREEN_LIGHT)
            {
                printf("Green light on\n");
                current_light = YELLOW_LIGHT;
            }
            else if(current_light == YELLOW_LIGHT)
            {
                printf("Yellow light on\n");
                current_light = RED_LIGHT;
            }
            else
            {
                printf("Red light on\n");
                current_light = YELLOW_LIGHT;
            }
        }

        current_pedestrian_cycle_time++;
        if(current_pedestrian_cycle_time == pedestrian_cycle_time)
        {
            current_pedestrian_cycle_time = 0;
            pedestrian_light++;
            if(pedestrian_light == GREEN_LIGHT)
            {
                printf("Pedestrian green light on\n");
                pedestrian_light = RED_LIGHT;
            }
            else if(pedestrian_light == RED_LIGHT)
            {
                printf("Pedestrian red light on\n");
                pedestrian_light = GREEN_LIGHT;
            }
        }

        sleep(1);
    }

    return 0;
}