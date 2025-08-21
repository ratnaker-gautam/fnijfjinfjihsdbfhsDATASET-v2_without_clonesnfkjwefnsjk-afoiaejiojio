//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define TURN_RADIUS 50

typedef struct Car {
    int x, y;
    int direction;
    int speed;
} Car;

Car car;

void moveCar(int direction, int speed) {
    switch (direction) {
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

    car.speed = speed;
}

void turnCar(int angle) {
    car.direction += angle;
    if (car.direction > 3) {
        car.direction = 0;
    } else if (car.direction < 0) {
        car.direction = 3;
    }
}

int main() {
    car.x = 0;
    car.y = 0;
    car.direction = 0;
    car.speed = 0;

    srand(time(NULL));

    // Simulate remote control input
    moveCar(rand() % 4, rand() % MAX_SPEED);
    turnCar(rand() % TURN_RADIUS);

    // Display car's position
    printf("Car position: (%d, %d)\n", car.x, car.y);

    return 0;
}