//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Elevator {
    int floor;
    int direction;
    int status;
};

void update_floor(struct Elevator* elevator, int new_floor) {
    elevator->floor = new_floor;
}

void update_direction(struct Elevator* elevator, int new_direction) {
    elevator->direction = new_direction;
}

void update_status(struct Elevator* elevator, int new_status) {
    elevator->status = new_status;
}

int main() {
    struct Elevator elevator;
    elevator.floor = 0;
    elevator.direction = 1;
    elevator.status = 1;

    printf("Initial state: floor %d, direction %d, status %d\n", elevator.floor, elevator.direction, elevator.status);

    // Simulate elevator movement
    int floors[] = {0, 1, 2, 3, 4};
    int n = sizeof(floors) / sizeof(floors[0]);

    for (int i = 0; i < n; i++) {
        if (elevator.floor == floors[i]) {
            if (elevator.direction == 1) {
                elevator.floor++;
            } else if (elevator.direction == 2) {
                elevator.floor--;
            }
            update_floor(&elevator, elevator.floor);
            update_direction(&elevator, elevator.direction);
        }

        if (elevator.floor == floors[i] && elevator.status == 0) {
            elevator.status = 1;
            update_status(&elevator, elevator.status);
        } else if (elevator.floor == floors[i] && elevator.status == 1) {
            elevator.status = 2;
            update_status(&elevator, elevator.status);
        } else if (elevator.floor == floors[i] && elevator.status == 2) {
            elevator.status = 0;
            update_status(&elevator, elevator.status);
        }

        printf("Elevator state: floor %d, direction %d, status %d\n", elevator.floor, elevator.direction, elevator.status);
    }

    return 0;
}