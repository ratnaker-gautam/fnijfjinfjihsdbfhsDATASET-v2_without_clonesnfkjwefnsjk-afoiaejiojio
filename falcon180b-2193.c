//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define ELEVATOR_SPEED 1

int main() {
    int elevators[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i] = 0;
    }

    int passengers[NUM_FLOORS];
    for (int i = 0; i < NUM_FLOORS; i++) {
        passengers[i] = 0;
    }

    int current_floor = 0;
    int current_elevator = 0;
    int current_direction = 1;
    int elevator_wait_time = 0;

    srand(time(NULL));
    for (int i = 0; i < NUM_FLOORS; i++) {
        int num_passengers = rand() % 4 + 1;
        passengers[i] = num_passengers;
        printf("There are %d passengers on floor %d.\n", num_passengers, i);
    }

    while (1) {
        printf("Current floor: %d\n", current_floor);
        printf("Current elevator: %d\n", current_elevator);
        printf("Current direction: %d\n", current_direction);
        printf("Elevator wait time: %d\n", elevator_wait_time);

        int choice = rand() % 4;
        switch (choice) {
            case 0:
                elevators[current_elevator] += ELEVATOR_SPEED;
                if (elevators[current_elevator] >= NUM_FLOORS) {
                    elevators[current_elevator] = 0;
                }
                break;
            case 1:
                elevators[current_elevator] -= ELEVATOR_SPEED;
                if (elevators[current_elevator] <= 0) {
                    elevators[current_elevator] = NUM_FLOORS - 1;
                }
                break;
            case 2:
                if (current_floor == elevators[current_elevator]) {
                    current_direction = 1;
                } else if (current_floor > elevators[current_elevator]) {
                    current_direction = 0;
                } else {
                    current_direction = -1;
                }
                break;
            case 3:
                if (current_floor == elevators[current_elevator]) {
                    current_direction = -1;
                } else if (current_floor < elevators[current_elevator]) {
                    current_direction = 0;
                } else {
                    current_direction = 1;
                }
                break;
        }

        elevator_wait_time++;
        if (elevator_wait_time >= 10) {
            elevator_wait_time = 0;
            current_floor += current_direction;
            if (current_floor < 0) {
                current_floor = NUM_FLOORS - 1;
            } else if (current_floor >= NUM_FLOORS) {
                current_floor = 0;
            }

            if (passengers[current_floor] > 0) {
                elevators[current_elevator] = current_floor;
                passengers[current_floor] -= 1;
                printf("Passenger picked up at floor %d.\n", current_floor);
            }
        }
    }

    return 0;
}