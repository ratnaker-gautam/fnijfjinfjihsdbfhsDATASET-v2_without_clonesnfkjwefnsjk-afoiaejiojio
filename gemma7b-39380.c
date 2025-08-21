//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car
{
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow(int time)
{
    srand(time);

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
    }

    for (int t = 0; t < time; t++)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            cars[i].position += cars[i].speed * cars[i].direction;

            if (cars[i].position >= MAX_LANE - 1)
            {
                cars[i].direction *= -1;
            }

            if (cars[i].position <= 0)
            {
                cars[i].direction *= -1;
            }
        }
    }
}

int main()
{
    simulateTrafficFlow(1000);

    return 0;
}