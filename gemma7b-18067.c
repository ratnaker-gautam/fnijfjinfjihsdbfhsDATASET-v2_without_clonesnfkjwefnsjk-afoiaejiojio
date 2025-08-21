//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car
{
    int position;
    int speed;
    int direction;
} Car;

void simulateTrafficFlow(Car cars[], int numCars)
{
    time_t start = time(NULL);
    while (time(NULL) - start < 60)
    {
        for (int i = 0; i < numCars; i++)
        {
            switch (cars[i].direction)
            {
                case 1:
                    cars[i].position++;
                    if (cars[i].position >= ROAD_LENGTH)
                        cars[i].direction = -1;
                    break;
                case -1:
                    cars[i].position--;
                    if (cars[i].position <= 0)
                        cars[i].direction = 1;
                    break;
            }
        }

        printf("Time: %ld, Cars: ", time(NULL) - start);
        for (int i = 0; i < numCars; i++)
        {
            printf("%d ", cars[i].position);
        }
        printf("\n");

        sleep(1);
    }
}

int main()
{
    Car cars[MAX_CARS];
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % ROAD_LENGTH;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 2;
    }

    simulateTrafficFlow(cars, MAX_CARS);

    return 0;
}