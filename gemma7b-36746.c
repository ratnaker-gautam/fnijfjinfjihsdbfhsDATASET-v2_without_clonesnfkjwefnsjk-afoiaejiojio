//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define TURN_RADIUS 20

typedef struct Car {
    int x, y, facing, speed;
} Car;

Car car;

void initCar() {
    car.x = 10;
    car.y = 10;
    car.facing = 0;
    car.speed = 0;
}

void moveCar(int direction) {
    switch (direction) {
        case 0:
            car.speed = MAX_SPEED;
            break;
        case 1:
            car.speed = MAX_SPEED;
            car.facing = 90;
            break;
        case 2:
            car.speed = MAX_SPEED;
            car.facing = 180;
            break;
        case 3:
            car.speed = MAX_SPEED;
            car.facing = 270;
            break;
        default:
            car.speed = 0;
            break;
    }
}

void turnCar(int angle) {
    int newFacing = car.facing + angle;
    if (newFacing < 0) {
        newFacing = 360 + newFacing;
    } else if (newFacing >= 360) {
        newFacing = newFacing - 360;
    }
    car.facing = newFacing;
}

int main() {
    initCar();

    // Simulate remote control inputs
    moveCar(1);
    turnCar(90);
    moveCar(2);
    turnCar(180);
    moveCar(0);

    // Print the car's final position
    printf("Car's position: (%d, %d)\n", car.x, car.y);

    return 0;
}