//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

struct car
{
    int x;
    int y;
    int direction;
    int speed;
    int lane;
};

void simulateTrafficFlow(struct car cars[], int numCars)
{
    for (int i = 0; i < numCars; i++)
    {
        cars[i].x++;
        cars[i].y++;

        switch (cars[i].direction)
        {
            case 0:
                cars[i].lane = 0;
                break;
            case 1:
                cars[i].lane = 1;
                break;
            case 2:
                cars[i].lane = 2;
                break;
            case 3:
                cars[i].lane = 3;
                break;
        }

        if (cars[i].x >= 5)
        {
            cars[i].direction = (cars[i].direction + 1) % 4;
            cars[i].x = 0;
            cars[i].y = 0;
        }
    }
}

int main()
{
    struct car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 3;
        cars[i].lane = rand() % 4;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}