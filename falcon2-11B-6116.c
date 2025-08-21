//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
    int speed;
    int doorOpen;
} elevator;

void initElevator(elevator* e) {
    e->floor = 1;
    e->direction = 1;
    e->speed = 1;
    e->doorOpen = 0;
}

void printElevator(elevator e) {
    printf("Floor: %d\n", e.floor);
    printf("Direction: %d\n", e.direction);
    printf("Speed: %d\n", e.speed);
    printf("Door Open: %d\n", e.doorOpen);
}

void moveElevator(elevator* e) {
    if (e->floor == 1) {
        e->direction *= -1;
    } else if (e->floor == 10) {
        e->direction *= -1;
        e->speed *= -1;
    } else {
        e->floor += e->direction;
    }
    e->speed += 1;
    e->speed %= 10;
    e->doorOpen ^= 1;
}

int main() {
    srand(time(NULL));

    elevator e1, e2, e3;
    initElevator(&e1);
    initElevator(&e2);
    initElevator(&e3);

    while (1) {
        printElevator(e1);
        printElevator(e2);
        printElevator(e3);

        moveElevator(&e1);
        moveElevator(&e2);
        moveElevator(&e3);

        printf("\n");
    }

    return 0;
}