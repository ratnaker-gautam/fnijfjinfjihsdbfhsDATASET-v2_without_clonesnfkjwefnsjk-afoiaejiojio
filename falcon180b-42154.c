//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_TIME 5
#define YELLOW_TIME 3
#define GREEN_TIME 8

#define NUM_ROADS 4

int current_light[NUM_ROADS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int current_road = 0;
int current_time = 0;

void change_light()
{
    current_time += 1;
    if (current_time >= RED_TIME)
    {
        current_light[current_road] = YELLOW_LIGHT;
        current_time = 0;
    }
    else if (current_time >= YELLOW_TIME)
    {
        current_light[current_road] = GREEN_LIGHT;
        current_time = 0;
    }
    else if (current_time >= GREEN_TIME)
    {
        current_light[current_road] = RED_LIGHT;
        current_time = 0;
    }
}

void traffic_light_controller()
{
    int i = 0;
    while (1)
    {
        for (i = 0; i < NUM_ROADS; i++)
        {
            if (current_light[i] == RED_LIGHT)
            {
                printf("Road %d: Red light\n", i);
            }
            else if (current_light[i] == YELLOW_LIGHT)
            {
                printf("Road %d: Yellow light\n", i);
            }
            else if (current_light[i] == GREEN_LIGHT)
            {
                printf("Road %d: Green light\n", i);
            }
        }
        change_light();
        usleep(100000);
    }
}

int main()
{
    srand(time(NULL));
    int i = rand() % NUM_ROADS;
    current_road = i;
    current_light[i] = RED_LIGHT;
    traffic_light_controller();
    return 0;
}