//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: accurate
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car
{
    int x;
    int y;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % MAX_LANE;
        cars[i].y = rand() % MAX_LANE;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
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
                cars[i].x--;
                break;
            case 2:
                cars[i].y++;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x + MAX_LANE) % MAX_LANE;
        cars[i].y = (cars[i].y + MAX_LANE) % MAX_LANE;
    }
}

void drawCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("Car %d: (%d, %d), Direction: %d, Speed: %d\n", i, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }
}

int main()
{
    initializeCars();
    moveCars();
    drawCars();

    return 0;
}