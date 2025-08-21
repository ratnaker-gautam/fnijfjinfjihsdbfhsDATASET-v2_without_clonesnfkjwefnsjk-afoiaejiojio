//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

typedef struct {
    int floor;
    bool up;
    bool down;
} Elevator;

typedef struct {
    int num_elevators;
    Elevator elevators[MAX_ELEVATORS];
} ElevatorSystem;

void move_elevator(ElevatorSystem *es, int elevator_index) {
    Elevator *elevator = &es->elevators[elevator_index];

    if (elevator->up) {
        elevator->floor++;
    } else if (elevator->down) {
        elevator->floor--;
    }

    // Check if the elevator has reached its destination
    if (elevator->up && elevator->floor == MAX_FLOORS - 1) {
        elevator->up = false;
    } else if (elevator->down && elevator->floor == 0) {
        elevator->down = false;
    }
}

void update_elevator_system(ElevatorSystem *es) {
    for (int i = 0; i < es->num_elevators; i++) {
        move_elevator(es, i);
    }
}

void print_elevator_system(ElevatorSystem *es) {
    for (int i = 0; i < es->num_elevators; i++) {
        Elevator elevator = es->elevators[i];
        printf("Elevator %d: floor %d, up %d, down %d\n", i, elevator.floor, elevator.up, elevator.down);
    }
}

int main() {
    ElevatorSystem es = {
        .num_elevators = 4,
        .elevators = {
            {
                .floor = 0,
                .up = true,
                .down = false,
            },
            {
                .floor = 5,
                .up = false,
                .down = true,
            },
            {
                .floor = 2,
                .up = true,
                .down = false,
            },
            {
                .floor = 7,
                .up = false,
                .down = true,
            },
        },
    };

    for (int i = 0; i < 10; i++) {
        update_elevator_system(&es);
        print_elevator_system(&es);
        printf("\n");
    }

    return 0;
}