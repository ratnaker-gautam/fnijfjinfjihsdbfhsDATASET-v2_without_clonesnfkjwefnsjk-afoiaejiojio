//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define LIGHT_COUNT 4
#define LIGHT_DURATION 5

int main()
{
    int light_state[LIGHT_COUNT] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
    int current_light = RED_LIGHT;
    int light_duration = LIGHT_DURATION;
    int pedestrian_count = 0;
    int vehicle_count = 0;

    srand(time(NULL));

    while(1)
    {
        printf("Current light: %s\n", (current_light == RED_LIGHT)? "Red" : (current_light == YELLOW_LIGHT)? "Yellow" : (current_light == GREEN_LIGHT)? "Green" : "Pedestrian");
        printf("Pedestrian count: %d\n", pedestrian_count);
        printf("Vehicle count: %d\n", vehicle_count);

        if(current_light == RED_LIGHT)
        {
            printf("Stopping vehicles...\n");
            vehicle_count = 0;
            pedestrian_count++;

            if(pedestrian_count == 10)
            {
                current_light = YELLOW_LIGHT;
                printf("Switching to yellow light...\n");
            }
        }
        else if(current_light == YELLOW_LIGHT)
        {
            printf("Slowing down vehicles...\n");
            vehicle_count++;

            if(vehicle_count == 5)
            {
                current_light = GREEN_LIGHT;
                printf("Switching to green light...\n");
            }
        }
        else if(current_light == GREEN_LIGHT)
        {
            printf("Allowing vehicles to pass...\n");
            vehicle_count++;

            if(vehicle_count == 10)
            {
                current_light = YELLOW_LIGHT;
                printf("Switching to yellow light...\n");
            }
        }
        else if(current_light == PEDESTRIAN_LIGHT)
        {
            printf("Allowing pedestrians to cross...\n");
            pedestrian_count++;

            if(pedestrian_count == 10)
            {
                current_light = RED_LIGHT;
                printf("Switching to red light...\n");
            }
        }

        sleep(light_duration);
    }

    return 0;
}