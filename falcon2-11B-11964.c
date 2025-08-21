//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Car {
    int speed;
    int direction;
} Car;

typedef struct Joystick {
    int left;
    int right;
} Joystick;

void updateCarPosition(Car *car, Joystick *joystick) {
    if (joystick->left == 1) {
        car->speed = -10;
        car->direction = 1;
    } else if (joystick->right == 1) {
        car->speed = 10;
        car->direction = -1;
    } else {
        car->speed = 0;
        car->direction = 0;
    }
}

void simulateCarMovement(Car *car) {
    int x = car->speed * car->direction;
    printf("Car position: %d\n", x);
}

int main() {
    srand(time(NULL));

    Car car;
    Joystick joystick;

    car.speed = rand() % 50;
    car.direction = rand() % 2;

    joystick.left = 0;
    joystick.right = 0;

    while (1) {
        updateCarPosition(&car, &joystick);
        simulateCarMovement(&car);

        joystick.left = 0;
        joystick.right = 0;
    }

    return 0;
}