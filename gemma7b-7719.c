//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Car {
    int x, y, facing, speed, turning;
} Car;

Car car;

void move_car() {
    switch (car.facing) {
        case 0:
            car.x++;
            break;
        case 1:
            car.y++;
            break;
        case 2:
            car.x--;
            break;
        case 3:
            car.y--;
            break;
    }

    car.speed--;

    if (car.speed < 0) {
        car.speed = 0;
    }
}

void turn_car(int direction) {
    car.turning = direction;

    switch (direction) {
        case 0:
            car.facing = (car.facing + 1) % 4;
            break;
        case 1:
            car.facing = (car.facing - 1) % 4;
            break;
    }

    car.turning = 0;
}

int main() {
    car.x = 0;
    car.y = 0;
    car.facing = 0;
    car.speed = MAX_SPEED;

    srand(time(NULL));

    for (int i = 0; i < 1000; i++) {
        move_car();
        turn_car(rand() % 2);
    }

    return 0;
}