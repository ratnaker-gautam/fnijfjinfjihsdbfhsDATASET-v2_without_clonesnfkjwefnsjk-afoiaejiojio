//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

typedef struct Car {
    int wheels;
    int engine;
    int speed;
} Car;

void drive(Car *car) {
    printf("The car is driving at %d mph\n", car->speed);
}

void stop(Car *car) {
    printf("The car is stopped\n");
}

void change_wheels(Car *car, int new_wheels) {
    car->wheels = new_wheels;
    printf("The car now has %d wheels\n", car->wheels);
}

void change_engine(Car *car, int new_engine) {
    car->engine = new_engine;
    printf("The car now has a %d horsepower engine\n", car->engine);
}

int main() {
    Car car;
    car.wheels = 4;
    car.engine = 200;
    car.speed = 60;

    printf("The car is a 4-wheeled sedan with a 200 horsepower engine.\n");
    printf("It's driving at 60 mph.\n");

    drive(&car);
    printf("\n");

    change_wheels(&car, 6);
    change_engine(&car, 300);
    printf("\n");

    printf("The car is now a 6-wheeled SUV with a 300 horsepower engine.\n");
    printf("It's driving at 60 mph.\n");

    drive(&car);
    printf("\n");

    stop(&car);
    printf("The car is now stopped.\n");

    return 0;
}