//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_ROAD 10

typedef struct Car
{
    int x, y;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initialize_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % MAX_ROAD;
        cars[i].y = rand() % MAX_ROAD;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5;
    }
}

void update_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].x--;
                break;
            case 2:
                cars[i].y++;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x >= MAX_ROAD) ? 0 : cars[i].x;
        cars[i].x = (cars[i].x < 0) ? MAX_ROAD - 1 : cars[i].x;
        cars[i].y = (cars[i].y >= MAX_ROAD) ? 0 : cars[i].y;
        cars[i].y = (cars[i].y < 0) ? MAX_ROAD - 1 : cars[i].y;
    }
}

void draw_road()
{
    for (int i = 0; i < MAX_ROAD; i++)
    {
        for (int j = 0; j < MAX_ROAD; j++)
        {
            if (i == 0 || i == MAX_ROAD - 1)
            {
                printf("%c", '-');
            }
            else if (j == 0 || j == MAX_ROAD - 1)
            {
                printf("%c", '|');
            }
            else
            {
                printf("%c", '.');
            }
        }

        printf("\n");
    }
}

int main()
{
    initialize_cars();

    for (int t = 0; t < 10; t++)
    {
        update_cars();
        draw_road();
    }

    return 0;
}