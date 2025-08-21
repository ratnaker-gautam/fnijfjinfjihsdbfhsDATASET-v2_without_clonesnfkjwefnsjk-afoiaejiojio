//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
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

void initialize_cars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 1000;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
    }
}

void move_cars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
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

        printf("Car %d: Lane %d, Position %d, Speed %d, Direction %d\n", i, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
    }
}

int main()
{
    Car cars[MAX_CARS];
    initialize_cars(cars);
    move_cars(cars);

    return 0;
}