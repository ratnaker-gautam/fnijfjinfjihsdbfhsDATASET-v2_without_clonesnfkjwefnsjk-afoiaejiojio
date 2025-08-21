//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5

typedef struct Car
{
    int x, y, direction, speed;
    char model[20];
} Car;

void moveCars(Car *cars)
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

        cars[i].speed++;
    }
}

int main()
{
    srand(time(NULL));

    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
        strcpy(cars[i].model, "Ford");
    }

    moveCars(cars);

    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("%s (%d, %d) is moving at speed %d.\n", cars[i].model, cars[i].x, cars[i].y, cars[i].speed);
    }

    return 0;
}