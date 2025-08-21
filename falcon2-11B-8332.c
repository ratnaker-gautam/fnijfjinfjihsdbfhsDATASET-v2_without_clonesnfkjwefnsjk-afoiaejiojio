//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int speed;
    int direction;
} Elevator;

int main() {
    Elevator elevator;
    elevator.floor = 0;
    elevator.speed = 1;
    elevator.direction = 0;

    srand(time(NULL));

    while (1) {
        printf("Current Floor: %d\n", elevator.floor);
        printf("Current Speed: %d\n", elevator.speed);
        printf("Current Direction: %d\n\n", elevator.direction);

        if (elevator.floor == 0) {
            elevator.direction = rand() % 2;
        } else if (elevator.floor == 1) {
            elevator.direction = 0;
        } else if (elevator.floor == 2) {
            elevator.direction = 1;
        }

        if (elevator.direction == 0) {
            elevator.speed = rand() % 3;
        } else if (elevator.direction == 1) {
            elevator.speed = rand() % 3;
        }

        if (elevator.speed == 0) {
            elevator.direction = (elevator.direction + 1) % 2;
        } else if (elevator.speed == 1) {
            elevator.direction = (elevator.direction + 1) % 2;
        } else if (elevator.speed == 2) {
            elevator.direction = (elevator.direction + 1) % 2;
        }

        elevator.floor += elevator.speed;

        if (elevator.floor >= 3) {
            elevator.floor = 0;
        }

        if (elevator.floor < 0) {
            elevator.floor = 3;
        }

        printf("New Floor: %d\n", elevator.floor);
        printf("New Speed: %d\n", elevator.speed);
        printf("New Direction: %d\n\n", elevator.direction);

        sleep(1);
    }

    return 0;
}