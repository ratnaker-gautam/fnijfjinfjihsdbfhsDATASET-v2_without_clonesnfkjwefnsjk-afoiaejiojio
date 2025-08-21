//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

int main()
{
    int current_light = RED_LIGHT;
    time_t start_time = time(NULL);

    while(1)
    {
        time_t current_time = time(NULL);
        int duration_elapsed = difftime(current_time, start_time);

        if(duration_elapsed >= RED_LIGHT_DURATION)
        {
            current_light = YELLOW_LIGHT;
            start_time = current_time;
        }
        else if(duration_elapsed >= YELLOW_LIGHT_DURATION)
        {
            current_light = GREEN_LIGHT;
            start_time = current_time;
        }
        else if(duration_elapsed >= GREEN_LIGHT_DURATION)
        {
            current_light = RED_LIGHT;
            start_time = current_time;
        }

        switch(current_light)
        {
            case RED_LIGHT:
                printf("The light is currently red.\n");
                break;
            case YELLOW_LIGHT:
                printf("The light is currently yellow.\n");
                break;
            case GREEN_LIGHT:
                printf("The light is currently green.\n");
                break;
        }

        sleep(1);
    }

    return 0;
}