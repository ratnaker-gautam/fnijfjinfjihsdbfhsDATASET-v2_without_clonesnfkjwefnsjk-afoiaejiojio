//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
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

void initializeCars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }
}

void moveCars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
        }

        if (cars[i].position > 100)
        {
            cars[i].direction = 1;
            cars[i].position = 0;
        }

        if (cars[i].position < 0)
        {
            cars[i].direction = 0;
            cars[i].position = 100;
        }
    }
}

int main()
{
    Car cars[MAX_CARS];
    initializeCars(cars);

    for (int i = 0; i < 100; i++)
    {
        moveCars(cars);
    }

    return 0;
}