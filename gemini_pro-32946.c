//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include <math.h>

#define MAX_SPEED 10
#define MAX_TURN 30

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Command;

typedef struct {
    double x, y;
    double angle;
    double speed;
} Car;

void init_car(Car *car) {
    car->x = 0;
    car->y = 0;
    car->angle = 0;
    car->speed = 0;
}

void move_car(Car *car, Command command) {
    switch (command) {
        case FORWARD:
            car->x += car->speed * cos(car->angle);
            car->y += car->speed * sin(car->angle);
            break;
        case BACKWARD:
            car->x -= car->speed * cos(car->angle);
            car->y -= car->speed * sin(car->angle);
            break;
        case LEFT:
            car->angle -= MAX_TURN * M_PI / 180;
            break;
        case RIGHT:
            car->angle += MAX_TURN * M_PI / 180;
            break;
        case STOP:
            car->speed = 0;
            break;
    }
}

void print_car(Car *car) {
    printf("Car: x=%f, y=%f, angle=%f, speed=%f\n", car->x, car->y, car->angle, car->speed);
}

int main() {
    Car car;
    init_car(&car);

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        Command command = rand() % 5;
        move_car(&car, command);
        print_car(&car);
    }

    return 0;
}