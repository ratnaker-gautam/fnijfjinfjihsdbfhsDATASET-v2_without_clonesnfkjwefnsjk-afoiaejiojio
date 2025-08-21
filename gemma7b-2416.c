//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void move_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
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
    }
}

void draw_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].position)
        {
            case 0:
                printf("Car %d is at the beginning.\n", i + 1);
                break;
            case 1:
                printf("Car %d is in the middle.\n", i + 1);
                break;
            case 2:
                printf("Car %d is at the end.\n", i + 1);
                break;
        }
    }
}

int main()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = 0;
        cars[i].direction = 0;
        cars[i].speed = 5;
    }

    move_cars();
    draw_cars();

    return 0;
}