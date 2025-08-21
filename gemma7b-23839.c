//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Car {
    int x, y, facing, speed;
    char name[20];
} Car;

Car myCar;

void initializeCar() {
    myCar.x = 0;
    myCar.y = 0;
    myCar.facing = 0;
    myCar.speed = 0;
    strcpy(myCar.name, "Rusty");
}

void moveCar(int direction, int distance) {
    switch (direction) {
        case 0:
            myCar.x += distance;
            break;
        case 1:
            myCar.y += distance;
            break;
        case 2:
            myCar.x -= distance;
            break;
        case 3:
            myCar.y -= distance;
            break;
    }
}

void changeDirection(int newDirection) {
    myCar.facing = newDirection;
}

void accelerate(int acceleration) {
    if (acceleration > MAX_SPEED) {
        myCar.speed = MAX_SPEED;
    } else {
        myCar.speed += acceleration;
    }
}

void decelerate(int deceleration) {
    if (myCar.speed - deceleration > 0) {
        myCar.speed -= deceleration;
    } else {
        myCar.speed = 0;
    }
}

int main() {
    initializeCar();

    // Drive forward for 5 units
    moveCar(0, 5);

    // Turn right
    changeDirection(1);

    // Drive forward for 3 units
    moveCar(0, 3);

    // Slow down
    decelerate(2);

    // Stop
    myCar.speed = 0;

    // Print final position
    printf("X: %d, Y: %d\n", myCar.x, myCar.y);

    return 0;
}