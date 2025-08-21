//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5

typedef struct Car
{
    int x, y, direction, speed;
    char name[20];
} Car;

void move_car(Car *car)
{
    switch (car->direction)
    {
        case 0:
            car->x++;
            break;
        case 1:
            car->y++;
            break;
        case 2:
            car->x--;
            break;
        case 3:
            car->y--;
            break;
    }

    car->speed++;

    if (car->speed > 10)
    {
        car->speed = 10;
    }
}

void main()
{
    srand(time(NULL));

    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
        sprintf(cars[i].name, "Car %d", i + 1);
    }

    for (int t = 0; t < 100; t++)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            move_car(&cars[i]);
        }

        printf("Time: %d\n", t);

        for (int i = 0; i < MAX_CARS; i++)
        {
            printf("%s: X: %d, Y: %d, Speed: %d\n", cars[i].name, cars[i].x, cars[i].y, cars[i].speed);
        }

        printf("\n");
    }
}