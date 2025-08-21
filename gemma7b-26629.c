//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: automated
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
    int time = 0;
    while (time < 100)
    {
        for (int i = 0; i < numCars; i++)
        {
            switch (cars[i].direction)
            {
                case 0:
                    cars[i].position++;
                    if (cars[i].position >= MAX_LANE)
                        cars[i].direction = 1;
                    break;
                case 1:
                    cars[i].position--;
                    if (cars[i].position <= 0)
                        cars[i].direction = 0;
                    break;
            }
        }

        time++;
    }
}

int main()
{
    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % MAX_LANE;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}