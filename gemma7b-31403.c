//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10

typedef struct Car
{
    int x_position;
    int y_position;
    int current_speed;
    int direction;
} Car;

Car car;

void move_car()
{
    switch (car.direction)
    {
        case 0:
            car.x_position++;
            break;
        case 1:
            car.y_position++;
            break;
        case 2:
            car.x_position--;
            break;
        case 3:
            car.y_position--;
            break;
    }

    car.current_speed--;

    if (car.current_speed < 0)
    {
        car.direction = 4;
    }
}

int main()
{
    car.x_position = 0;
    car.y_position = 0;
    car.current_speed = MAX_SPEED;
    car.direction = 0;

    while (1)
    {
        move_car();

        printf("Position: (%d, %d), Speed: %d, Direction: %d\n", car.x_position, car.y_position, car.current_speed, car.direction);

        if (car.current_speed == 0)
        {
            break;
        }
    }

    return 0;
}