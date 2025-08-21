//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 5;
    }
}

void simulateTrafficFlow()
{
    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position += cars[i].speed * cars[i].direction * 0.01 * (double)rand() / RAND_MAX;

        if (cars[i].position >= 100)
        {
            cars[i].direction *= -1;
            cars[i].position = 0;
        }
        else if (cars[i].position <= 0)
        {
            cars[i].direction *= -1;
            cars[i].position = 100;
        }
    }
}

int main()
{
    initializeCars();
    simulateTrafficFlow();

    return 0;
}