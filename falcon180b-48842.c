//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_DELAY 5
#define PEDESTRIAN_LIGHT_DELAY 10

int main()
{
    int current_light = RED_LIGHT;
    int pedestrian_light = RED_LIGHT;
    int light_change_delay = LIGHT_CHANGE_DELAY;
    int pedestrian_light_delay = PEDESTRIAN_LIGHT_DELAY;

    while(1)
    {
        printf("Current Light: ");
        switch(current_light)
        {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            default:
                printf("Invalid\n");
        }

        printf("Pedestrian Light: ");
        switch(pedestrian_light)
        {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            default:
                printf("Invalid\n");
        }

        if(current_light == RED_LIGHT)
        {
            pedestrian_light = GREEN_LIGHT;
        }
        else if(current_light == GREEN_LIGHT)
        {
            pedestrian_light = RED_LIGHT;
        }

        if(pedestrian_light == RED_LIGHT)
        {
            current_light = GREEN_LIGHT;
        }
        else if(pedestrian_light == GREEN_LIGHT)
        {
            current_light = RED_LIGHT;
        }

        sleep(light_change_delay);
        sleep(pedestrian_light_delay);
    }

    return 0;
}