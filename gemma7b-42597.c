//Gemma-7B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CARS 5

typedef struct Car
{
    char name[20];
    int speed;
    int position;
    int direction;
} Car;

void initialize_cars(Car *cars)
{
    for (int i = 0; i < MAX_NUM_CARS; i++)
    {
        cars[i].name[0] = '\0';
        cars[i].speed = 0;
        cars[i].position = 0;
        cars[i].direction = 0;
    }
}

void move_cars(Car *cars)
{
    for (int i = 0; i < MAX_NUM_CARS; i++)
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

int main()
{
    srand(time(NULL));

    Car cars[MAX_NUM_CARS];
    initialize_cars(cars);

    move_cars(cars);

    for (int i = 0; i < MAX_NUM_CARS; i++)
    {
        printf("%s is at position %d.\n", cars[i].name, cars[i].position);
    }

    return 0;
}