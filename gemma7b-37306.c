//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5
#define ROAD_LENGTH 10

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

void move_cars(Car *cars)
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
                cars[i].direction = 0;
                break;
            case 3:
                cars[i].position--;
                cars[i].direction = 1;
                break;
        }

        if (cars[i].position >= ROAD_LENGTH)
        {
            cars[i].position = 0;
        }
        if (cars[i].position < 0)
        {
            cars[i].position = ROAD_LENGTH - 1;
        }
    }
}

int main()
{
    srand(time(NULL));

    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 3 + 1;
    }

    int time = 0;

    while (1)
    {
        move_cars(cars);

        time++;

        if (time % 50 == 0)
        {
            printf("Time: %d\n", time);
        }

        if (cars[0].position == cars[1].position)
        {
            printf("Crash!\n");
            break;
        }
    }

    return 0;
}