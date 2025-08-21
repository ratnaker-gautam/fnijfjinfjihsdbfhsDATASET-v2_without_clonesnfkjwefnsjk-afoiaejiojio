//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

#define GREEN_TIME 15
#define RED_TIME 15
#define YELLOW_TIME 5
#define LIGHT_DELAY 1

int main()
{
    bool green, red, yellow;
    srand(time(0));

    green = true;
    red = false;
    yellow = false;

    while (1)
    {
        if (green)
        {
            printf("Green\n");
            printf("Red\n");
            printf("Yellow\n");
            printf("\n");
            sleep(GREEN_TIME);
            green = false;
            red = true;
        }
        else if (red)
        {
            printf("Red\n");
            printf("Green\n");
            printf("Yellow\n");
            printf("\n");
            sleep(RED_TIME);
            red = false;
            green = true;
        }
        else if (yellow)
        {
            printf("Yellow\n");
            printf("Red\n");
            printf("Green\n");
            printf("\n");
            sleep(YELLOW_TIME);
            yellow = false;
            green = true;
        }
        else
        {
            printf("Off\n");
            printf("\n");
            sleep(LIGHT_DELAY);
            green = true;
            red = false;
            yellow = false;
        }
    }

    return 0;
}