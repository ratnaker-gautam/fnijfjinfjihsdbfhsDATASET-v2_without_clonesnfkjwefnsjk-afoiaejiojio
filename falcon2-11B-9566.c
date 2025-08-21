//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: calm
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct Car {
    char *name;
    int speed;
};

void start_car(struct Car *car) {
    printf("Starting %s...\n", car->name);
    car->speed = 0;
}

void stop_car(struct Car *car) {
    printf("Stopping %s...\n", car->name);
    car->speed = 0;
}

void accelerate(struct Car *car, int amount) {
    if (car->speed < 100) {
        car->speed += amount;
    } else {
        printf("Max speed reached!\n");
    }
}

void brake(struct Car *car, int amount) {
    if (car->speed > 0) {
        car->speed -= amount;
    } else {
        printf("Car is already stopped!\n");
    }
}

int main() {
    struct Car car = {"Toyota", 0};
    start_car(&car);
    printf("Car is running at %d mph\n", car.speed);

    printf("Accelerating...\n");
    accelerate(&car, 20);
    printf("Car is now running at %d mph\n", car.speed);

    printf("Braking...\n");
    brake(&car, 50);
    printf("Car is now running at %d mph\n", car.speed);

    printf("Stopping the car...\n");
    stop_car(&car);
    printf("Car is stopped!\n");

    return 0;
}