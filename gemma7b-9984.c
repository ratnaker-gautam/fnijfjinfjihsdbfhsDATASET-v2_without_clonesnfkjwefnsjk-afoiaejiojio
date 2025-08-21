//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WHEELS 4
#define MAX_SPEED 10

typedef struct Car {
    int x, y, direction, speed;
    int wheels[NUM_WHEELS];
} Car;

Car createCar() {
    Car car;
    car.x = 0;
    car.y = 0;
    car.direction = 0;
    car.speed = 0;
    for (int i = 0; i < NUM_WHEELS; i++) {
        car.wheels[i] = 0;
    }
    return car;
}

void moveCar(Car *car, int direction, int speed) {
    switch (direction) {
        case 0:
            car->speed = speed;
            break;
        case 1:
            car->speed = speed;
            car->direction = 1;
            break;
        case 2:
            car->speed = speed;
            car->direction = 2;
            break;
        case 3:
            car->speed = speed;
            car->direction = 3;
            break;
    }
}

int main() {
    Car car = createCar();
    moveCar(&car, 1, 5);
    moveCar(&car, 2, 3);
    moveCar(&car, 0, 2);
    moveCar(&car, 3, 4);

    printf("Car's position: (%d, %d)\n", car.x, car.y);
    printf("Car's direction: %d\n", car.direction);

    return 0;
}