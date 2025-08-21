//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_ROAD 100

typedef struct Car
{
    int x, y;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % MAX_ROAD;
        cars[i].y = rand() % MAX_ROAD;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 4;
    }
}

void moveCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x + cars[i].speed) % MAX_ROAD;
        cars[i].y = (cars[i].y + cars[i].speed) % MAX_ROAD;
    }
}

void printCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("Car %d: (%d, %d) Speed: %d Direction: %d\n", i, cars[i].x, cars[i].y, cars[i].speed, cars[i].direction);
    }
}

int main()
{
    initializeCars();
    moveCars();
    printCars();

    return 0;
}