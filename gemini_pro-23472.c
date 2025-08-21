//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef enum
{
    EAST,
    WEST,
    NORTH,
    SOUTH
} Direction;

typedef struct
{
    int x;
    int y;
    Direction direction;
    int speed;
} Car;

int main()
{
    srand(time(NULL));

    const int width = 100;
    const int height = 100;
    Car cars[1000];
    int num_cars = 0;

    for (int i = 0; i < 1000; i++)
    {
        Car car;
        car.x = rand() % width;
        car.y = rand() % height;
        car.direction = rand() % 4;
        car.speed = rand() % 10 + 1;
        cars[num_cars++] = car;
    }

    while (1)
    {
        for (int i = 0; i < num_cars; i++)
        {
            Car* car = &cars[i];
            switch (car->direction)
            {
                case EAST:
                    car->x += car->speed;
                    if (car->x > width)
                    {
                        car->x = 0;
                    }
                    break;
                case WEST:
                    car->x -= car->speed;
                    if (car->x < 0)
                    {
                        car->x = width;
                    }
                    break;
                case NORTH:
                    car->y += car->speed;
                    if (car->y > height)
                    {
                        car->y = 0;
                    }
                    break;
                case SOUTH:
                    car->y -= car->speed;
                    if (car->y < 0)
                    {
                        car->y = height;
                    }
                    break;
            }

            // Check for collisions

            for (int j = i + 1; j < num_cars; j++)
            {
                Car* other_car = &cars[j];

                if (car->x == other_car->x && car->y == other_car->y)
                {
                    // Collision!

                    car->direction = rand() % 4;
                    other_car->direction = rand() % 4;
                }
            }
        }

        // Draw the cars

        for (int i = 0; i < num_cars; i++)
        {
            Car* car = &cars[i];

            printf("%c", car->direction == EAST ? '>' : car->direction == WEST ? '<' : car->direction == NORTH ? '^' : 'v');
        }

        printf("\n");
    }

    return 0;
}