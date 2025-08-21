//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANE 3
#define NUM_CARS 10

typedef struct Car
{
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[NUM_CARS];

void simulateTrafficFlow()
{
    time_t t;
    srand(time(NULL));

    for (t = 0; t < 1000; t++)
    {
        for (int i = 0; i < NUM_CARS; i++)
        {
            cars[i].position++;

            if (cars[i].position >= NUM_LANE * 10)
            {
                cars[i].direction *= -1;
                cars[i].position = 0;
            }

            if (cars[i].direction == 1)
            {
                cars[i].lane++;
            }
            else if (cars[i].direction == -1)
            {
                cars[i].lane--;
            }
        }

        printf("Traffic flow simulation:\n");
        for (int i = 0; i < NUM_CARS; i++)
        {
            printf("Car %d: lane %d, position %d, speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
        }

        printf("\n");
    }
}

int main()
{
    simulateTrafficFlow();

    return 0;
}