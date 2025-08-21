//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floors;
    int current_floor;
    int passengers;
    int elevator_speed;
    int direction;
} Elevator;

Elevator create_elevator(int floors, int current_floor, int passengers, int elevator_speed, int direction) {
    Elevator elevator;
    elevator.floors = floors;
    elevator.current_floor = current_floor;
    elevator.passengers = passengers;
    elevator.elevator_speed = elevator_speed;
    elevator.direction = direction;
    return elevator;
}

void move_elevator(Elevator elevator) {
    int next_floor = elevator.current_floor + elevator.direction;
    if (next_floor >= elevator.floors) {
        next_floor -= elevator.floors;
    }
    elevator.current_floor = next_floor;
}

void add_passenger(Elevator elevator) {
    elevator.passengers++;
}

void remove_passenger(Elevator elevator) {
    elevator.passengers--;
}

int main() {
    srand(time(0));
    Elevator elevator = create_elevator(10, 5, 3, 1, 1);
    while (elevator.passengers > 0) {
        move_elevator(elevator);
        add_passenger(elevator);
        printf("Elevator moved to floor %d\n", elevator.current_floor);
        printf("Passengers: %d\n", elevator.passengers);
        remove_passenger(elevator);
    }
    printf("Elevator arrived at floor %d\n", elevator.current_floor);
    printf("Passengers: %d\n", elevator.passengers);
    return 0;
}