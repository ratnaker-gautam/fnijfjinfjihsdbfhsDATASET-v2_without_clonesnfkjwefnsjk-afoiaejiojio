//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main()
{
    int state = RED;
    int countdown = 0;
    int timer = 0;
    int delay = 0;

    printf("Traffic Light Controller\n");
    printf("-------------------------\n");

    while(1)
    {
        if(state == RED)
        {
            printf("Red Light\n");
            countdown = 10;
        }
        else if(state == YELLOW)
        {
            printf("Yellow Light\n");
            countdown = 5;
        }
        else if(state == GREEN)
        {
            printf("Green Light\n");
            countdown = 20;
        }

        delay = countdown * 1000;
        timer = delay - (delay % 1000);
        usleep(timer);

        if(countdown == 0)
        {
            state = (state + 1) % 3;
            countdown = (state == RED)? 10 : 20;
        }
        else
        {
            countdown--;
        }
    }

    return 0;
}