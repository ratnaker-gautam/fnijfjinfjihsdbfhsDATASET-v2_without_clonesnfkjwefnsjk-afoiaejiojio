//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LANE 3
#define MAX_CARS 10

typedef struct Car
{
    int lane;
    int position;
    int speed;
    int destination;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5 + 1;
        cars[i].destination = rand() % MAX_LANE;
    }
}

void moveCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position += cars[i].speed;

        if (cars[i].position >= 100)
        {
            cars[i].position = 0;
            cars[i].lane = rand() % MAX_LANE;
            cars[i].destination = rand() % MAX_LANE;
        }

        switch (cars[i].lane)
        {
            case 0:
                printf("Car %d is on lane 0, position %d, speed %d, destination lane %d\n", i, cars[i].position, cars[i].speed, cars[i].destination);
                break;
            case 1:
                printf("Car %d is on lane 1, position %d, speed %d, destination lane %d\n", i, cars[i].position, cars[i].speed, cars[i].destination);
                break;
            case 2:
                printf("Car %d is on lane 2, position %d, speed %d, destination lane %d\n", i, cars[i].position, cars[i].speed, cars[i].destination);
                break;
        }
    }
}

int main()
{
    initializeCars();
    moveCars();

    return 0;
}