//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
#define MAX_LANE 3

typedef struct Car
{
    int lane;
    int position;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }
}

void updateCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position += cars[i].speed * cars[i].direction;

        if (cars[i].position >= MAX_LANE - 1)
        {
            cars[i].direction = -1;
        }
        else if (cars[i].position <= 0)
        {
            cars[i].direction = 1;
        }
    }
}

void drawCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("Car %d: Lane %d, Position %d, Speed %d, Direction %d\n", i + 1, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
    }
}

int main()
{
    initializeCars();
    updateCars();
    drawCars();

    return 0;
}