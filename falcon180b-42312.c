//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3

void initialize()
{
    srand(time(0));
    printf("Traffic light controller initialized.\n");
}

void simulate_traffic_light()
{
    int current_light = rand() % 3;
    printf("Current light: ");
    switch (current_light)
    {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Green\n");
            break;
        case 2:
            printf("Yellow\n");
            break;
    }
    int duration = 0;
    switch (current_light)
    {
        case 0:
            duration = RED_LIGHT_DURATION;
            break;
        case 1:
            duration = GREEN_LIGHT_DURATION;
            break;
        case 2:
            duration = YELLOW_LIGHT_DURATION;
            break;
    }
    printf("Duration: %d seconds\n", duration);
    sleep(duration);
}

int main()
{
    initialize();
    while (1)
    {
        simulate_traffic_light();
    }
    return 0;
}