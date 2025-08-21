//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: careful
#include <stdlib.h>
#include <stdio.h>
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

void simulateTrafficFlow(Car cars[], int numCars)
{
    for (int i = 0; i < numCars; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].position++;
                if (cars[i].position >= MAX_LANE - 1)
                {
                    cars[i].direction = 1;
                }
                break;
            case 1:
                cars[i].position--;
                if (cars[i].position <= 0)
                {
                    cars[i].direction = 0;
                }
                break;
        }
    }
}

int main()
{
    Car cars[MAX_CARS];
    int numCars = 5;

    for (int i = 0; i < numCars; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 10;
        cars[i].direction = rand() % 2;
    }

    simulateTrafficFlow(cars, numCars);

    for (int i = 0; i < numCars; i++)
    {
        printf("Car %d is at lane %d, position %d, and speed %d\n", i, cars[i].lane, cars[i].position, cars[i].speed);
    }

    return 0;
}