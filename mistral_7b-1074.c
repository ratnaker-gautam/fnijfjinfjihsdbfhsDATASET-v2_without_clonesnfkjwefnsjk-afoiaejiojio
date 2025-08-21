//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 10
#define SPEED 5

typedef struct {
    int floor;
    int door_open;
} ElevatorFloor;

ElevatorFloor floors[FLOORS];
int current_floor = 0;
int moving_up = 1;
int moving = 0;

void print_status() {
    printf("-----------------------\n");
    printf("Current Floor: %d\n", current_floor);
    printf("Doors: ");
    for (int i = 0; i < FLOORS; i++) {
        printf("%s%d ", i == current_floor ? "[" : "", floors[i].door_open);
    }
    printf("\n");
    printf("-----------------------\n");
}

void move_up() {
    moving = 1;
    moving_up = 1;
    for (int i = current_floor; i < FLOORS && floors[i].door_open; i++) {
        if (i == current_floor + 1) {
            floors[i].door_open = 1;
            printf("Elevator reached floor %d. Doors opening.\n", i);
            sleep(1);
        }
        floors[i].floor = i;
    }
    current_floor++;
    moving_up = 0;
    moving = 0;
}

void move_down() {
    moving = 1;
    moving_up = 0;
    for (int i = current_floor; i > 0 && floors[i - 1].door_open; i--) {
        if (i == current_floor - 1) {
            floors[i].door_open = 1;
            printf("Elevator reached floor %d. Doors opening.\n", i);
            sleep(1);
        }
        floors[i].floor = i;
    }
    current_floor--;
    moving = 0;
}

void simulate_elevator() {
    srand(time(NULL));
    int button_pressed = rand() % FLOORS;
    printf("Button pressed on floor %d\n", button_pressed);

    for (int i = 0; i < 5; i++) {
        if (current_floor == button_pressed) {
            printf("You are already on floor %d\n", button_pressed);
            continue;
        }

        if (moving) {
            if (moving_up && current_floor < button_pressed) {
                printf("Elevator is moving up. Waiting to reach floor %d.\n", button_pressed);
                continue;
            }
            if (!moving_up && current_floor > button_pressed) {
                printf("Elevator is moving down. Waiting to reach floor %d.\n", button_pressed);
                continue;
            }
        }

        if (current_floor < button_pressed) {
            move_up();
        } else {
            move_down();
        }

        print_status();
    }
}

int main() {
    for (int i = 0; i < FLOORS; i++) {
        floors[i].floor = i;
        floors[i].door_open = 0;
    }

    simulate_elevator();

    return 0;
}