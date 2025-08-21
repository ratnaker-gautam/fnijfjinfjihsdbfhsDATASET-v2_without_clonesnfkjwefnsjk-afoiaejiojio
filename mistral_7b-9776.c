//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define BUTTON_PRESSED 1
#define BUTTON_RELEASED 0

int current_floor = 0;
int buttons[NUM_FLOORS] = {0};

void elevator_movement(int floor_to_go) {
    int direction = 1;
    int speed = 2;

    if (floor_to_go < current_floor) {
        direction = -1;
    }

    while (abs(current_floor - floor_to_go) > 0) {
        printf("Elevator is moving to floor %d...\n", floor_to_go);
        current_floor += direction;
        sleep(speed);
    }

    printf("Elevator has reached floor %d.\n", floor_to_go);
}

void simulate_button_press(int floor) {
    buttons[floor] = BUTTON_PRESSED;
    printf("Button on floor %d pressed.\n", floor);
}

void simulate_button_release(int floor) {
    buttons[floor] = BUTTON_RELEASED;
    printf("Button on floor %d released.\n", floor);
}

void check_buttons() {
    for (int floor = 0; floor < NUM_FLOORS; floor++) {
        if (buttons[floor] == BUTTON_PRESSED) {
            elevator_movement(floor);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        int floor = rand() % NUM_FLOORS;
        simulate_button_press(floor);
        sleep(1);
        simulate_button_release(floor);
    }

    while (1) {
        check_buttons();
    }

    return 0;
}