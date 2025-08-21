//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOOR_COUNT 5
#define MAX_PASSENGERS 5
#define MAX_FLOORS 10

typedef struct {
    int floor;
    int passengers;
} floor_info;

typedef struct {
    int floor;
    int passengers;
    int time_to_move;
} elevator_info;

floor_info floors[FLOOR_COUNT];
elevator_info elevators[MAX_FLOORS];
int num_floors;
int num_elevators;
int elevator_position[MAX_FLOORS];
int num_passengers;
int num_moving;

void initialize_floors(void) {
    int i;
    for (i = 0; i < num_floors; i++) {
        floors[i].floor = i;
        floors[i].passengers = 0;
    }
}

void initialize_elevators(void) {
    int i;
    for (i = 0; i < num_elevators; i++) {
        elevators[i].floor = 0;
        elevators[i].passengers = 0;
        elevators[i].time_to_move = 0;
    }
}

void initialize_elevator_position(void) {
    int i;
    for (i = 0; i < num_elevators; i++) {
        elevator_position[i] = 0;
    }
}

void initialize_passengers(void) {
    int i;
    for (i = 0; i < num_passengers; i++) {
        int floor;
        int passengers = rand() % MAX_PASSENGERS + 1;
        floor = rand() % num_floors;
        while (floors[floor].passengers >= MAX_PASSENGERS) {
            floor = rand() % num_floors;
        }
        floors[floor].passengers += passengers;
    }
}

void initialize_elevator_positions(void) {
    int i;
    for (i = 0; i < num_elevators; i++) {
        elevator_position[i] = rand() % num_floors;
    }
}

void initialize_elevators_and_floors(void) {
    srand(time(NULL));
    initialize_elevators();
    initialize_elevator_position();
    initialize_passengers();
    initialize_elevator_positions();
    num_floors = FLOOR_COUNT;
    num_elevators = MAX_FLOORS;
    num_passengers = rand() % MAX_PASSENGERS + 1;
}

void print_elevator_positions(void) {
    int i;
    for (i = 0; i < num_elevators; i++) {
        printf("Elevator %d: Floor %d\n", i, elevator_position[i]);
    }
}

void move_passengers(void) {
    int i;
    for (i = 0; i < num_passengers; i++) {
        int floor = floors[elevator_position[rand() % num_elevators]].floor;
        int passengers = floors[floor].passengers;
        floors[floor].passengers -= passengers;
        elevator_position[rand() % num_elevators] = floor;
        elevator_position[rand() % num_elevators] += 1;
    }
}

int main(void) {
    initialize_elevators_and_floors();
    print_elevator_positions();
    while (num_passengers > 0) {
        move_passengers();
        print_elevator_positions();
        num_passengers -= 1;
    }
    return 0;
}