//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} direction;

typedef struct {
    int x;
    int y;
    direction direction;
    bool isMoving;
} vehicle;

void moveVehicle(vehicle *v, direction d) {
    switch (d) {
        case FORWARD:
            v->y--;
            break;
        case BACKWARD:
            v->y++;
            break;
        case LEFT:
            v->x--;
            break;
        case RIGHT:
            v->x++;
            break;
        case STOP:
            v->isMoving = false;
            break;
    }
}

void printVehicle(vehicle *v) {
    printf("Vehicle is at (%d, %d) and is ", v->x, v->y);
    if (v->isMoving) {
        switch (v->direction) {
            case FORWARD:
                printf("moving forward.\n");
                break;
            case BACKWARD:
                printf("moving backward.\n");
                break;
            case LEFT:
                printf("moving left.\n");
                break;
            case RIGHT:
                printf("moving right.\n");
                break;
        }
    } else {
        printf("stopped.\n");
    }
}

int main() {
    vehicle v = {0, 0, FORWARD, true};

    srand(time(NULL));

    while (true) {
        // Get a random direction.
        direction d = rand() % 5;

        // Move the vehicle.
        moveVehicle(&v, d);

        // Print the vehicle's position and direction.
        printVehicle(&v);
    }

    return 0;
}