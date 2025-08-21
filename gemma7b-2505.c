//Gemma-7B DATASET v1.0 Category: Table Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 8

typedef struct Car
{
    char name[20];
    int speed;
    int position;
    int lane;
} Car;

Car cars[MAX_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].name[0] = '\0';
        cars[i].speed = 0;
        cars[i].position = 0;
        cars[i].lane = 0;
    }
}

void moveCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].position++;
        if (cars[i].position % 5 == 0)
        {
            cars[i].lane++;
            if (cars[i].lane > 2)
            {
                cars[i].lane = 0;
            }
        }
    }
}

void displayCars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        printf("%s is in lane %d, position %d, speed %d\n", cars[i].name, cars[i].lane, cars[i].position, cars[i].speed);
    }
}

int main()
{
    initializeCars();

    for (int i = 0; i < 10; i++)
    {
        moveCars();
        displayCars();
    }

    return 0;
}