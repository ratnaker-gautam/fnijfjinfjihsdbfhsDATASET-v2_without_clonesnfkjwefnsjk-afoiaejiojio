//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 20

struct car
{
    int position;
    int direction;
    int speed;
    char color;
};

void simulateTrafficFlow(struct car *cars)
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position++;
        switch (cars[i].direction)
        {
            case 1:
                if (cars[i].position >= 10)
                {
                    cars[i].direction = -1;
                }
                break;
            case -1:
                if (cars[i].position <= 0)
                {
                    cars[i].direction = 1;
                }
                break;
        }

        switch (cars[i].color)
        {
            case 'R':
                printf("Red car %d is moving with speed %d at position %d\n", i, cars[i].speed, cars[i].position);
                break;
            case 'G':
                printf("Green car %d is moving with speed %d at position %d\n", i, cars[i].speed, cars[i].position);
                break;
            case 'B':
                printf("Blue car %d is moving with speed %d at position %d\n", i, cars[i].speed, cars[i].position);
                break;
        }
    }
}

int main()
{
    struct car cars[MAX_CARS];

    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position = rand() % 11;
        cars[i].direction = rand() % 2 - 1;
        cars[i].speed = rand() % 5 + 1;
        cars[i].color = 'R' + i % 3;
    }

    simulateTrafficFlow(cars);

    return 0;
}