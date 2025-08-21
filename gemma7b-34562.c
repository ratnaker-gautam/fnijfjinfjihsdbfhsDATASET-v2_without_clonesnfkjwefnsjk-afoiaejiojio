//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

typedef struct Car
{
    int x, y, dir, speed;
} Car;

void simulateTraffic(Car cars[])
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].dir)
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

        if (cars[i].speed > 5)
        {
            cars[i].speed = 5;
        }

        if (cars[i].x >= 10 || cars[i].x <= 0)
        {
            cars[i].dir = (cars[i].dir + 1) % 4;
        }

        if (cars[i].y >= 10 || cars[i].y <= 0)
        {
            cars[i].dir = (cars[i].dir + 1) % 4;
        }
    }
}

int main()
{
    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % 11;
        cars[i].y = rand() % 11;
        cars[i].dir = rand() % 4;
        cars[i].speed = rand() % 6;
    }

    time_t tStart = time(NULL);

    while (time(NULL) - tStart < 10)
    {
        simulateTraffic(cars);

        for (int i = 0; i < MAX_CARS; i++)
        {
            printf("Car %d: x = %d, y = %d, dir = %d, speed = %d\n", i, cars[i].x, cars[i].y, cars[i].dir, cars[i].speed);
        }

        printf("\n");

        sleep(1);
    }

    return 0;
}