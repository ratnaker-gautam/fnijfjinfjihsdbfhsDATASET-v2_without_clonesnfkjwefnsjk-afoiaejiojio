//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_OF_CARS 10

typedef struct Car
{
    int x, y, z;
    char name[20];
    double speed;
    double direction;
} Car;

Car cars[MAX_NUM_OF_CARS];

void update_car_positions()
{
    for (int i = 0; i < MAX_NUM_OF_CARS; i++)
    {
        cars[i].x += (int)(cars[i].speed * sin(cars[i].direction) * 0.1);
        cars[i].y += (int)(cars[i].speed * cos(cars[i].direction) * 0.1);
    }
}

void handle_user_input()
{
    char input[20];
    scanf("%s", input);

    for (int i = 0; i < MAX_NUM_OF_CARS; i++)
    {
        if (strcmp(input, cars[i].name) == 0)
        {
            printf("Enter your new direction (N, S, E, W): ");
            scanf("%lf", &cars[i].direction);

            printf("Enter your new speed (0-10): ");
            scanf("%lf", &cars[i].speed);
        }
    }
}

int main()
{
    int num_of_cars = 2;

    for (int i = 0; i < num_of_cars; i++)
    {
        strcpy(cars[i].name, "Car #");
        cars[i].x = 0;
        cars[i].y = 0;
        cars[i].z = 0;
        cars[i].speed = 5;
        cars[i].direction = 0;
    }

    update_car_positions();

    while (1)
    {
        handle_user_input();
        update_car_positions();

        for (int i = 0; i < num_of_cars; i++)
        {
            printf("Car #%s is at (x, y) = (%d, %d)\n", cars[i].name, cars[i].x, cars[i].y);
        }

        printf("\n");
    }

    return 0;
}