//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Car {
    int x, y, facing, speed;
    char name[20];
} Car;

Car createCar(char *name) {
    Car car;
    car.x = 0;
    car.y = 0;
    car.facing = 0;
    car.speed = 0;
    strcpy(car.name, name);
    return car;
}

void moveCar(Car *car, int direction, int speed) {
    switch (direction) {
        case 0:
            car->speed = speed;
            car->x++;
            break;
        case 1:
            car->speed = speed;
            car->y++;
            break;
        case 2:
            car->speed = speed;
            car->x--;
            break;
        case 3:
            car->speed = speed;
            car->y--;
            break;
    }
}

int main() {
    Car myCar = createCar("The Red Rocket");
    moveCar(&myCar, 0, MAX_SPEED);
    moveCar(&myCar, 1, MAX_SPEED);
    moveCar(&myCar, 2, MAX_SPEED);
    moveCar(&myCar, 3, MAX_SPEED);

    printf("The position of %s is: (%d, %d)\n", myCar.name, myCar.x, myCar.y);

    return 0;
}