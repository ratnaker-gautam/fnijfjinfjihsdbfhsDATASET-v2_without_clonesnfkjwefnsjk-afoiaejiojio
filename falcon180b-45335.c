//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_WAIT_TIME 10

int floors[MAX_FLOORS];
int passengers[MAX_PASSENGERS];
int num_floors = 0;
int num_passengers = 0;
int elevator_pos = 0;
int elevator_dir = 0;
int elevator_wait_time = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i] = rand() % (MAX_FLOORS - 1) + 1;
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i] = rand() % (MAX_FLOORS - 1) + 1;
    }

    num_floors = MAX_FLOORS;
    num_passengers = MAX_PASSENGERS;
    elevator_pos = rand() % num_floors;
    elevator_dir = 1;
    elevator_wait_time = rand() % MAX_WAIT_TIME;
}

void move_elevator(int target_floor) {
    int steps = abs(target_floor - elevator_pos);

    if (elevator_dir == 1 && target_floor > elevator_pos) {
        for (int i = 0; i < steps; i++) {
            elevator_pos++;
            printf("Elevator moving up to floor %d\n", elevator_pos);
            sleep(1);
        }
    } else if (elevator_dir == -1 && target_floor < elevator_pos) {
        for (int i = 0; i < steps; i++) {
            elevator_pos--;
            printf("Elevator moving down to floor %d\n", elevator_pos);
            sleep(1);
        }
    }
}

void pick_up_passenger(int passenger_floor) {
    if (elevator_pos == passenger_floor) {
        printf("Passenger picked up at floor %d\n", passenger_floor);
    } else {
        move_elevator(passenger_floor);
        printf("Passenger picked up at floor %d\n", passenger_floor);
    }
}

void drop_off_passenger(int passenger_floor) {
    if (elevator_pos == passenger_floor) {
        printf("Passenger dropped off at floor %d\n", passenger_floor);
    } else {
        move_elevator(passenger_floor);
        printf("Passenger dropped off at floor %d\n", passenger_floor);
    }
}

int main() {
    init();

    while (num_passengers > 0) {
        int target_floor = passengers[num_passengers - 1];
        num_passengers--;

        if (elevator_pos == target_floor) {
            pick_up_passenger(target_floor);
        } else {
            drop_off_passenger(target_floor);
        }

        printf("Current elevator position: floor %d\n", elevator_pos);
        sleep(elevator_wait_time);
    }

    return 0;
}