//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_STEPS 1000

typedef struct Car
{
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = 0;
        cars[i].direction = 1;
        cars[i].speed = 1;
    }
}

void simulateTrafficFlow()
{
    for (int step = 0; step < MAX_STEPS; step++)
    {
        for (int i = 0; i < MAX_CARS; i++)
        {
            switch (cars[i].direction)
            {
                case 1:
                    cars[i].position++;
                    if (cars[i].position >= 10)
                        cars[i].direction = -1;
                    break;
                case -1:
                    cars[i].position--;
                    if (cars[i].position <= 0)
                        cars[i].direction = 1;
                    break;
            }

            cars[i].speed++;
            if (cars[i].speed >= 5)
                cars[i].speed = 1;
        }

        printf("Step: %d\n", step);
        for (int i = 0; i < MAX_CARS; i++)
            printf("Car %d: Position: %d, Speed: %d\n", i, cars[i].position, cars[i].speed);
        printf("\n");
    }
}

int main()
{
    initializeCars();
    simulateTrafficFlow();

    return 0;
}