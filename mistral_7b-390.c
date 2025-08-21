//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_LEFT 0
#define TURN_RIGHT 1

typedef struct {
    int speed;
    int direction;
} vehicle_t;

void simulate(vehicle_t *vehicle) {
    switch (vehicle->direction) {
        case TURN_LEFT:
            vehicle->direction = (vehicle->direction + 1) % 2;
            printf("Turning %s\n", vehicle->direction == TURN_LEFT ? "left" : "right");
            break;
        case TURN_RIGHT:
            vehicle->direction = (vehicle->direction + 1) % 2;
            printf("Turning %s\n", vehicle->direction == TURN_LEFT ? "right" : "left");
            break;
        default:
            vehicle->speed += 1;
            if (vehicle->speed > MAX_SPEED) {
                vehicle->speed = MAX_SPEED;
            }
            printf("Moving forward at %d km/h\n", vehicle->speed);
            break;
    }
}

int main() {
    srand(time(NULL));
    vehicle_t car;
    car.speed = 0;
    car.direction = TURN_LEFT;

    for (int i = 0; i < 10; i++) {
        simulate(&car);
        if (rand() % 2 == 0) {
            car.direction = (car.direction + 1) % 2;
            printf("Suddenly turned %s\n", car.direction == TURN_LEFT ? "left" : "right");
        }
    }

    return 0;
}