//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 50

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

void move_cars(Car *cars, int num_cars)
{
    for (int i = 0; i < num_cars; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
            case 2:
                cars[i].position++;
                break;
            case 3:
                cars[i].position--;
                break;
        }

        cars[i].speed++;
    }
}

int main()
{
    Car cars[MAX_CARS];
    int num_cars = 10;

    for (int i = 0; i < num_cars; i++)
    {
        cars[i].position = rand() % 10;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }

    move_cars(cars, num_cars);

    for (int i = 0; i < num_cars; i++)
    {
        printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
    }

    return 0;
}