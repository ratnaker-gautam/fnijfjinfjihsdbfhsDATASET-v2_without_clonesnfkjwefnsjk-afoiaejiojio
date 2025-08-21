//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

struct car
{
    int x;
    int y;
    int direction;
    int speed;
    int destination;
};

void simulateTrafficFlow(struct car cars[], int numCars)
{
    int i;
    for (i = 0; i < numCars; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        if (cars[i].x == cars[i].destination && cars[i].y == cars[i].destination)
        {
            cars[i].direction = 0;
            cars[i].speed = 0;
        }
    }
}

int main()
{
    struct car cars[MAX_CARS];
    int numCars = 5;

    for (int i = 0; i < numCars; i++)
    {
        cars[i].x = i;
        cars[i].y = 0;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 3 + 1;
        cars[i].destination = rand() % 10;
    }

    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++)
    {
        printf("Car %d: x = %d, y = %d, direction = %d, speed = %d, destination = %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed, cars[i].destination);
    }

    return 0;
}