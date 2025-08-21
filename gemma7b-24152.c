//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Cars 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_Cars];

void initializeCars()
{
    for (int i = 0; i < MAX_Cars; i++)
    {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 2;
    }
}

void moveCars()
{
    for (int i = 0; i < MAX_Cars; i++)
    {
        switch (cars[i].direction)
        {
            case 1:
                cars[i].position++;
                break;
            case -1:
                cars[i].position--;
                break;
        }

        if (cars[i].position >= 10)
        {
            cars[i].direction = -1;
        }

        if (cars[i].position <= 0)
        {
            cars[i].direction = 1;
        }
    }
}

int main()
{
    initializeCars();

    for (int i = 0; i < 10; i++)
    {
        moveCars();
        printf("Time: %d\n", i);

        for (int j = 0; j < MAX_Cars; j++)
        {
            printf("Car %d: Position: %d, Direction: %d, Speed: %d\n", j, cars[j].position, cars[j].direction, cars[j].speed);
        }

        printf("\n");
    }

    return 0;
}