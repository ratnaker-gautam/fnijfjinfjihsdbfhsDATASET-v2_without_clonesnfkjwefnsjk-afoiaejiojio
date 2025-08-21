//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: systematic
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

void initialize_cars(Car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 100;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
    }
}

void simulate_traffic(Car *cars)
{
    for (int t = 0; t < 1000; t++)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            cars[i].position += cars[i].speed * t * cars[i].direction;

            if (cars[i].position >= 100)
            {
                cars[i].position = 0;
            }

            if (cars[i].position <= 0)
            {
                cars[i].position = 100;
            }
        }

        sleep(1);
    }
}

int main()
{
    Car cars[MAX_CARS];
    initialize_cars(cars);
    simulate_traffic(cars);

    return 0;
}