//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 3
#define TIMEOUT 5

int main()
{
    int current_state = 0;
    int timer = 0;
    int lanes[NUM_LANES] = {0, 0, 0};

    while (1)
    {
        switch (current_state)
        {
            case 0:
                printf("Lane 1: Green\n");
                lanes[0] = 1;
                timer = 0;
                current_state = 1;
                break;
            case 1:
                printf("Lane 2: Green\n");
                lanes[1] = 1;
                timer = 0;
                current_state = 2;
                break;
            case 2:
                printf("Lane 3: Green\n");
                lanes[2] = 1;
                timer = 0;
                current_state = 0;
                break;
            default:
                printf("Error!\n");
                break;
        }

        timer++;

        if (timer == TIMEOUT)
        {
            for (int i = 0; i < NUM_LANES; i++)
            {
                lanes[i] = 0;
            }
            current_state = 0;
            timer = 0;
        }

        sleep(1);
    }

    return 0;
}