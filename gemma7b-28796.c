//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void simulateTrafficFlow()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 1:
                cars[i].position++;
                break;
            case -1:
                cars[i].position--;
                break;
        }

        if (cars[i].position >= 10)
        {
            cars[i].direction = -1;
        }
        else if (cars[i].position <= 0)
        {
            cars[i].direction = 1;
        }
    }
}

int main()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % 11;
        cars[i].direction = rand() % 2 - 1;
        cars[i].speed = rand() % 5 + 1;
    }

    simulateTrafficFlow();

    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
    }

    return 0;
}