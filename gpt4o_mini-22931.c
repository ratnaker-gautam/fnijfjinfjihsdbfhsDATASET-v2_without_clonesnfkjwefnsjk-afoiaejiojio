//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

typedef enum {
    FORWARD, BACKWARD, LEFT, RIGHT, STOP
} Direction;

typedef struct {
    float speed;
    Direction direction;
} RemoteControlCar;

void initializeCar(RemoteControlCar* car) {
    car->speed = 0.0;
    car->direction = STOP;
    printf("Remote Control Car Initialized.\n");
}

void setSpeed(RemoteControlCar* car, float speed) {
    if (speed < 0) {
        printf("Speed cannot be negative. Setting speed to 0.\n");
        car->speed = 0;
    } else {
        car->speed = speed;
    }
    printf("Speed set to %.2f\n", car->speed);
}

void moveCar(RemoteControlCar* car) {
    switch (car->direction) {
        case FORWARD:
            printf("Car moving forward at %.2f speed.\n", car->speed);
            break;
        case BACKWARD:
            printf("Car moving backward at %.2f speed.\n", car->speed);
            break;
        case LEFT:
            printf("Car turning left at %.2f speed.\n", car->speed);
            break;
        case RIGHT:
            printf("Car turning right at %.2f speed.\n", car->speed);
            break;
        case STOP:
            printf("Car stopped.\n");
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

void setDirection(RemoteControlCar* car, Direction direction) {
    car->direction = direction;
    switch (car->direction) {
        case FORWARD:
            printf("Direction set to FORWARD.\n");
            break;
        case BACKWARD:
            printf("Direction set to BACKWARD.\n");
            break;
        case LEFT:
            printf("Direction set to LEFT.\n");
            break;
        case RIGHT:
            printf("Direction set to RIGHT.\n");
            break;
        case STOP:
            printf("Direction set to STOP.\n");
            break;
    }
}

void simulate(RemoteControlCar* car) {
    setSpeed(car, 10.0);
    setDirection(car, FORWARD);
    moveCar(car);
    sleep(2);

    setDirection(car, RIGHT);
    moveCar(car);
    sleep(2);

    setDirection(car, BACKWARD);
    moveCar(car);
    sleep(2);

    setDirection(car, LEFT);
    moveCar(car);
    sleep(2);

    setDirection(car, STOP);
    moveCar(car);
}

int main() {
    RemoteControlCar myCar;

    initializeCar(&myCar);
    printf("Starting simulation...\n");
    simulate(&myCar);

    printf("Simulation complete. Exiting program.\n");
    return 0;
}