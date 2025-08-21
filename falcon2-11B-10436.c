//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct elevator {
    int floor;
    int current_floor;
    int people;
    int max_people;
    int direction;
};

void move_up(struct elevator* elevator) {
    if (elevator->current_floor < elevator->floor) {
        elevator->current_floor++;
    }
}

void move_down(struct elevator* elevator) {
    if (elevator->current_floor > elevator->floor) {
        elevator->current_floor--;
    }
}

void add_person(struct elevator* elevator) {
    if (elevator->people < elevator->max_people) {
        elevator->people++;
    }
}

void remove_person(struct elevator* elevator) {
    if (elevator->people > 0) {
        elevator->people--;
    }
}

int main() {
    srand(time(0));

    struct elevator elevator;
    elevator.floor = rand() % 10 + 1;
    elevator.current_floor = elevator.floor;
    elevator.people = 0;
    elevator.max_people = 10;
    elevator.direction = 0;

    while (1) {
        printf("Current floor: %d\n", elevator.current_floor);

        if (elevator.direction == 0) {
            if (rand() % 100 < 50) {
                elevator.direction = 1;
            } else if (rand() % 100 < 50) {
                elevator.direction = 0;
            }
        } else if (elevator.direction == 1) {
            if (rand() % 100 < 50) {
                elevator.direction = 0;
            } else if (rand() % 100 < 50) {
                elevator.direction = 1;
            }
        }

        if (elevator.direction == 0) {
            move_up(&elevator);
            add_person(&elevator);
        } else if (elevator.direction == 1) {
            move_down(&elevator);
            remove_person(&elevator);
        }

        printf("People in elevator: %d\n", elevator.people);
        printf("Floor: %d\n", elevator.floor);

        sleep(1);
    }

    return 0;
}