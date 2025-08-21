//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car
{
    int position;
    int direction;
    int speed;
    int lane;
} Car;

void initializeCars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
        cars[i].lane = rand() % 3;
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

        if (cars[i].position >= ROAD_LENGTH)
        {
            cars[i].direction = 1;
            cars[i].position = ROAD_LENGTH - 1;
        }

        if (cars[i].position <= 0)
        {
            cars[i].direction = 0;
            cars[i].position = 0;
        }
    }
}

void printCars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("Car %d: position %d, direction %d, speed %d, lane %d\n", i, cars[i].position, cars[i].direction, cars[i].speed, cars[i].lane);
    }
}

int main()
{
    Car cars[MAX_CARS];

    initializeCars(cars);
    moveCars(cars);
    printCars(cars);

    return 0;
}