//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10

typedef struct Car
{
    int x_position;
    int y_position;
    int direction;
    int speed;
} Car;

Car car;

void move_car(int direction, int speed)
{
    switch (direction)
    {
        case 0:
            car.x_position++;
            break;
        case 1:
            car.x_position--;
            break;
        case 2:
            car.y_position++;
            break;
        case 3:
            car.y_position--;
            break;
    }

    car.speed = speed;
}

int main()
{
    car.x_position = 0;
    car.y_position = 0;
    car.direction = 0;
    car.speed = 0;

    move_car(2, MAX_SPEED);
    move_car(0, MAX_SPEED);
    move_car(1, MAX_SPEED);
    move_car(3, MAX_SPEED);

    printf("Car position: (%d, %d)\n", car.x_position, car.y_position);
    printf("Car speed: %d\n", car.speed);

    return 0;
}