//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct elevator {
    int floor;
    int direction;
    int speed;
};

struct elevator elevator1 = {5, 0, 1};
struct elevator elevator2 = {7, 1, 1};
struct elevator elevator3 = {10, 0, 1};

int main() {
    int i;
    srand(time(NULL));

    while (1) {
        for (i = 0; i < 1000; i++) {
            elevator1.floor = rand() % 20 + 1;
            elevator2.floor = rand() % 20 + 1;
            elevator3.floor = rand() % 20 + 1;

            if (elevator1.floor == elevator2.floor && elevator2.floor == elevator3.floor) {
                printf("Elevator 1, 2, and 3 are at the same floor! %d\n", elevator1.floor);
                elevator1.direction = rand() % 2 + 1;
                elevator2.direction = rand() % 2 + 1;
                elevator3.direction = rand() % 2 + 1;
            } else if (elevator1.floor == elevator2.floor) {
                elevator2.direction = elevator1.direction;
            } else if (elevator2.floor == elevator3.floor) {
                elevator3.direction = elevator2.direction;
            } else if (elevator1.floor == elevator3.floor) {
                elevator1.direction = elevator3.direction;
            }

            if (elevator1.direction == 0) {
                elevator1.speed = rand() % 2 + 1;
                if (elevator1.speed == 0) {
                    elevator1.direction = rand() % 2 + 1;
                }
            } else {
                elevator1.speed = rand() % 2 + 1;
                if (elevator1.speed == 0) {
                    elevator1.direction = rand() % 2 + 1;
                }
            }

            if (elevator2.direction == 0) {
                elevator2.speed = rand() % 2 + 1;
                if (elevator2.speed == 0) {
                    elevator2.direction = rand() % 2 + 1;
                }
            } else {
                elevator2.speed = rand() % 2 + 1;
                if (elevator2.speed == 0) {
                    elevator2.direction = rand() % 2 + 1;
                }
            }

            if (elevator3.direction == 0) {
                elevator3.speed = rand() % 2 + 1;
                if (elevator3.speed == 0) {
                    elevator3.direction = rand() % 2 + 1;
                }
            } else {
                elevator3.speed = rand() % 2 + 1;
                if (elevator3.speed == 0) {
                    elevator3.direction = rand() % 2 + 1;
                }
            }

            printf("Elevator 1 (%d): %d %d %d\n", elevator1.floor, elevator1.direction, elevator1.speed, elevator1.speed + elevator1.direction);
            printf("Elevator 2 (%d): %d %d %d\n", elevator2.floor, elevator2.direction, elevator2.speed, elevator2.speed + elevator2.direction);
            printf("Elevator 3 (%d): %d %d %d\n", elevator3.floor, elevator3.direction, elevator3.speed, elevator3.speed + elevator3.direction);
            printf("\n");
        }
    }

    return 0;
}