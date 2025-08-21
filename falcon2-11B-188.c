//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEVATOR_STORIES 10
#define MAX_ELEVATOR_CAPACITY 10

typedef struct elevator {
    int position;
    int direction;
} elevator;

int main() {
    srand(time(NULL));

    elevator elevators[MAX_ELEVATOR_STORIES];

    for (int i = 0; i < MAX_ELEVATOR_STORIES; i++) {
        elevators[i].position = rand() % (MAX_ELEVATOR_CAPACITY + 1);
        elevators[i].direction = rand() % 2 == 0? 1 : -1;
    }

    int current_story = 0;
    int current_floor = 0;

    int max_elevator_position = 0;

    while (1) {
        printf("Story: %d, Floor: %d\n", current_story, current_floor);

        for (int i = 0; i < MAX_ELEVATOR_STORIES; i++) {
            elevator elevator = elevators[i];
            int elevator_position = elevator.position + elevator.direction * (current_story - i);

            if (elevator_position > max_elevator_position) {
                max_elevator_position = elevator_position;
                current_floor = i + 1;
            }

            printf("Elevator %d: Position: %d, Direction: %d, Floor: %d\n", i, elevator_position, elevator.direction, elevator.position + elevator.direction * (current_story - i));
        }

        if (current_story >= MAX_ELEVATOR_STORIES) {
            break;
        }

        current_story++;
    }

    return 0;
}