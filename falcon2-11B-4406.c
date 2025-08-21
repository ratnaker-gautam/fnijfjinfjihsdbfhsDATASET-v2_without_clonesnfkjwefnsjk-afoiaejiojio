//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
} elevator_state_t;

typedef struct {
    int floor;
    int direction;
    int speed;
} elevator_movement_t;

int main() {
    srand(time(NULL));

    elevator_state_t current_state = {0, 0};
    elevator_movement_t movement = {0, 0, 0};
    int floor_counter = 0;
    int time_step = 1;
    int max_speed = 20;

    while (1) {
        printf("Current floor: %d\n", current_state.floor);
        printf("Current direction: %d\n", current_state.direction);

        movement.floor = rand() % 20;
        movement.direction = rand() % 2;
        movement.speed = rand() % max_speed + 1;

        switch (movement.direction) {
            case 0:
                if (current_state.direction == 0) {
                    current_state.floor--;
                    if (current_state.floor < 0) {
                        current_state.floor = 0;
                    }
                } else {
                    current_state.floor++;
                    if (current_state.floor > 20) {
                        current_state.floor = 20;
                    }
                }
                break;
            case 1:
                if (current_state.direction == 1) {
                    current_state.floor++;
                    if (current_state.floor > 20) {
                        current_state.floor = 20;
                    }
                } else {
                    current_state.floor--;
                    if (current_state.floor < 0) {
                        current_state.floor = 0;
                    }
                }
                break;
        }

        switch (movement.speed) {
            case 1:
                current_state.direction = 0;
                time_step = 2;
                break;
            case 2:
                current_state.direction = 1;
                time_step = 2;
                break;
        }

        if (current_state.direction == 0) {
            printf("Going down\n");
        } else {
            printf("Going up\n");
        }

        printf("Movement: %d %d %d\n", movement.floor, movement.direction, movement.speed);
        printf("Time step: %d\n", time_step);

        sleep(time_step);
    }

    return 0;
}