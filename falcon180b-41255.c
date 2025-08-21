//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10

enum {
    UP,
    DOWN,
    STOPPED
};

struct elevator {
    int current_floor;
    int current_direction;
    int num_passengers;
    int destination_floors[MAX_PASSENGERS];
    int num_destinations;
};

void elevator_move(struct elevator *elevator, int floor, int direction) {
    if (direction == UP && elevator->current_floor > floor) {
        elevator->current_floor--;
    } else if (direction == DOWN && elevator->current_floor < floor) {
        elevator->current_floor++;
    }
}

void elevator_stop(struct elevator *elevator) {
    elevator->current_direction = STOPPED;
}

void elevator_add_passenger(struct elevator *elevator, int floor, int destination_floor) {
    if (elevator->num_passengers < MAX_PASSENGERS) {
        elevator->destination_floors[elevator->num_destinations] = destination_floor;
        elevator->num_destinations++;
        elevator->num_passengers++;
    }
}

int main() {
    srand(time(NULL));

    struct elevator elevator;
    elevator.current_floor = rand() % NUM_FLOORS;
    elevator.current_direction = STOPPED;
    elevator.num_passengers = 0;
    elevator.num_destinations = 0;

    int num_passengers = rand() % MAX_PASSENGERS;

    for (int i = 0; i < num_passengers; i++) {
        int floor = rand() % NUM_FLOORS;
        int destination_floor = rand() % NUM_FLOORS;

        elevator_add_passenger(&elevator, floor, destination_floor);
    }

    int current_time = 0;

    while (elevator.num_passengers > 0) {
        printf("Current time: %d\n", current_time);
        printf("Elevator is on floor %d\n", elevator.current_floor);

        for (int i = 0; i < elevator.num_destinations; i++) {
            if (elevator.destination_floors[i] == elevator.current_floor) {
                elevator_stop(&elevator);
                current_time += rand() % 5 + 1; // Simulate time taken to pick up/drop off passengers
                elevator.num_passengers--;
                elevator.num_destinations--;
                i--;
            }
        }

        int num_buttons_pressed = rand() % 3;

        for (int j = 0; j < num_buttons_pressed; j++) {
            int button_floor = rand() % NUM_FLOORS;

            if (button_floor > elevator.current_floor && elevator.current_direction!= UP) {
                elevator_move(&elevator, button_floor, UP);
            } else if (button_floor < elevator.current_floor && elevator.current_direction!= DOWN) {
                elevator_move(&elevator, button_floor, DOWN);
            }
        }

        current_time++;
    }

    return 0;
}