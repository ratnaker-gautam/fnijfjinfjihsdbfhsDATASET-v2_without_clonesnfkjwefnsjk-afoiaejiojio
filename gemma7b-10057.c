//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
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

void initializeCars()
{
    for (int i = 0; i < NUM_CARS; i++)
    {
        cars[i].lane = rand() % NUM_LANE;
        cars[i].position = rand() % 1000;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 2;
    }
}

void updateCars()
{
    for (int i = 0; i < NUM_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].position += cars[i].speed;
                break;
            case 1:
                cars[i].position -= cars[i].speed;
                break;
        }

        if (cars[i].position > 1000)
        {
            cars[i].direction = 1;
            cars[i].position = 0;
        }

        if (cars[i].position < 0)
        {
            cars[i].direction = 0;
            cars[i].position = 1000;
        }
    }
}

void drawTrafficLight()
{
    printf("Traffic Light:\n");
    for (int i = 0; i < NUM_LANE; i++)
    {
        switch (cars[i].lane)
        {
            case 0:
                printf("Car %d is on lane 0.\n", cars[i].position);
                break;
            case 1:
                printf("Car %d is on lane 1.\n", cars[i].position);
                break;
            case 2:
                printf("Car %d is on lane 2.\n", cars[i].position);
                break;
        }
    }

    printf("\n");
}

int main()
{
    initializeCars();

    for (int i = 0; i < 10; i++)
    {
        updateCars();
        drawTrafficLight();
    }

    return 0;
}