//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define TURN_RADIUS 50

typedef struct Vehicle {
    int x, y, direction, speed;
    char status;
} Vehicle;

Vehicle car;

void initialize_vehicle() {
    car.x = 0;
    car.y = 0;
    car.direction = 0;
    car.speed = 0;
    car.status = 'A';
}

void move_vehicle() {
    switch (car.direction) {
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

    car.speed++;

    if (car.speed >= MAX_SPEED) {
        car.speed = MAX_SPEED;
    }

    if (car.x > 10 || car.x < 0) {
        car.direction = (car.direction + 1) % 4;
    }

    if (car.y > 10 || car.y < 0) {
        car.direction = (car.direction + 1) % 4;
    }
}

void turn_vehicle(int angle) {
    int new_direction = (car.direction + angle) % 4;

    if (new_direction == car.direction) {
        return;
    }

    car.direction = new_direction;

    if (angle > 0) {
        car.speed = 0;
    }
}

int main() {
    initialize_vehicle();

    while (1) {
        move_vehicle();
        turn_vehicle(rand() % 20 - 10);

        printf("X: %d, Y: %d, Direction: %d, Speed: %d\n", car.x, car.y, car.direction, car.speed);

        sleep(1);
    }

    return 0;
}