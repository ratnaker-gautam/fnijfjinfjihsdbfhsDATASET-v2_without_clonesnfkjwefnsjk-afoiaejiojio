//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#define MAX_FLOORS 5
#define MAX_BUTTONS 5

typedef struct {
    int floor;
    int button_pressed;
} Elevator;

typedef struct {
    int floor;
    int current_button;
    Elevator elevator[MAX_BUTTONS];
} Building;

void simulate_elevator(Building *building) {
    int current_floor = building->elevator[0].floor;
    int button_pressed = -1;

    while (1) {
        for (int i = 0; i < MAX_BUTTONS; i++) {
            if (building->elevator[i].button_pressed) {
                button_pressed = i;
                break;
            }
        }

        if (button_pressed != -1) {
            int button_floor = building->elevator[button_pressed].floor;
            int direction = (button_floor > current_floor) ? 1 : -1;

            for (int i = current_floor; i != button_floor; i += direction) {
                printf("Elevator is moving to floor %d...\n", i + 1);
                current_floor = i;
                sleep(1);
            }

            printf("Elevator has reached floor %d. Door opening...\n", button_floor + 1);
            building->elevator[button_pressed].button_pressed = 0;
            printf("Door closing...\n");
            sleep(1);

            button_pressed = -1;
        } else {
            printf("Elevator is idle on floor %d\n", current_floor + 1);
            sleep(1);
        }
    }
}

int main() {
    Building building;

    for (int i = 0; i < MAX_BUTTONS; i++) {
        building.elevator[i].floor = i + 1;
        building.elevator[i].button_pressed = 0;
    }

    building.current_button = 0;

    printf("Starting elevator simulation...\n");
    simulate_elevator(&building);

    return 0;
}