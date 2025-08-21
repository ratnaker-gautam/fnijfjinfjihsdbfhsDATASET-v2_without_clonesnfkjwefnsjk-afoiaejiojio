//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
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

Car cars[MAX_CARS];

void initialize_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 1000;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }
}

void simulate_traffic()
{
    for (int t = 0; t < 1000; t++)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            switch (cars[i].direction)
            {
                case 0:
                    cars[i].position += cars[i].speed;
                    if (cars[i].position >= 1000)
                        cars[i].direction = 1;
                    break;
                case 1:
                    cars[i].position -= cars[i].speed;
                    if (cars[i].position <= 0)
                        cars[i].direction = 0;
                    break;
            }

            cars[i].lane = rand() % MAX_LANE;
        }

        printf("Time: %d\n", t);
        for (int i = 0; i < MAX_CARS; i++)
        {
            printf("Car %d: Lane %d, Position %d, Speed %d, Direction %d\n", i, cars[i].lane, cars[i].position, cars[i].speed, cars[i].direction);
        }
        printf("\n");
    }
}

int main()
{
    initialize_cars();
    simulate_traffic();

    return 0;
}