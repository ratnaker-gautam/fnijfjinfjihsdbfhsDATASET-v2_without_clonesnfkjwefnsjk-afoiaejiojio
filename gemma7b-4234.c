//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car
{
    int x, y;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void init_cars()
{
    for (int i = 0; i < MAX_CARS; i++)
    {
        cars[i].x = rand() % ROAD_LENGTH;
        cars[i].y = rand() % ROAD_LENGTH;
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

        cars[i].x = (cars[i].x < 0) ? ROAD_LENGTH - 1 : (cars[i].x >= ROAD_LENGTH) ? 0 : cars[i].x;
        cars[i].y = (cars[i].y < 0) ? ROAD_LENGTH - 1 : (cars[i].y >= ROAD_LENGTH) ? 0 : cars[i].y;
    }
}

void draw_road()
{
    for (int i = 0; i < ROAD_LENGTH; i++)
    {
        for (int j = 0; j < ROAD_LENGTH; j++)
        {
            if (i == 0 || j == 0)
            {
                printf("%c", '-');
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
    init_cars();
    update_cars();
    draw_road();

    return 0;
}