//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Vehicle {
    int x, y, direction, speed;
} Vehicle;

void move_vehicle(Vehicle *v) {
    switch (v->direction) {
        case 0:
            v->x++;
            break;
        case 1:
            v->y++;
            break;
        case 2:
            v->x--;
            break;
        case 3:
            v->y--;
            break;
    }

    v->speed++;
    if (v->speed > MAX_SPEED) {
        v->speed = MAX_SPEED;
    }
}

int main() {
    Vehicle car = {0, 0, 0, 0};

    srand(time(NULL));

    while (1) {
        move_vehicle(&car);

        printf("X: %d, Y: %d, Direction: %d, Speed: %d\n", car.x, car.y, car.direction, car.speed);

        if (car.speed >= MAX_SPEED) {
            car.direction = (rand() % MAX_TURN) + 1;
            car.speed = 0;
        }
    }

    return 0;
}