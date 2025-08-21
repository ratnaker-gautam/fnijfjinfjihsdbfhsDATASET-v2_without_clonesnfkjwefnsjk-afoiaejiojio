//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

void simulateTrafficFlow(Car cars[], int numCars)
{
    for (int i = 0; i < numCars; i++)
    {
        cars[i].position++;
        if (cars[i].position >= MAX_CARS)
        {
            cars[i].direction *= -1;
            cars[i].position = 0;
        }
        if (cars[i].direction == 1)
        {
            printf("Car %d is moving right at position %d.\n", cars[i].position, cars[i].speed);
        }
        else
        {
            printf("Car %d is moving left at position %d.\n", cars[i].position, cars[i].speed);
        }
    }
}

int main()
{
    Car cars[MAX_CARS];
    int numCars = 5;

    for (int i = 0; i < numCars; i++)
    {
        cars[i].position = i;
        cars[i].direction = 1;
        cars[i].speed = rand() % 5 + 1;
    }

    simulateTrafficFlow(cars, numCars);

    return 0;
}