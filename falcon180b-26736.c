//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define MAX_WAIT_TIME 10
#define MAX_TRAVEL_TIME 10
#define MAX_PASSENGERS 4

typedef struct {
    int floor;
    int direction;
} Elevator;

typedef struct {
    int floor;
    int destination;
} Passenger;

Elevator elevators[NUM_FLOORS];
Passenger passengers[NUM_PASSENGERS];

void initialize() {
    int i, j;
    for(i=0; i<NUM_FLOORS; i++) {
        elevators[i].floor = i;
        elevators[i].direction = 0;
    }
    for(i=0; i<NUM_PASSENGERS; i++) {
        passengers[i].floor = rand()%NUM_FLOORS;
        passengers[i].destination = rand()%NUM_FLOORS;
    }
}

void moveElevator(int elevator, int direction) {
    if(direction == 1 && elevators[elevator].floor < NUM_FLOORS-1)
        elevators[elevator].floor++;
    else if(direction == -1 && elevators[elevator].floor > 0)
        elevators[elevator].floor--;
}

void movePassenger(int passenger) {
    int elevator = -1;
    int i;
    for(i=0; i<NUM_FLOORS; i++) {
        if(elevators[i].floor == passengers[passenger].floor && elevators[i].direction == 0) {
            elevator = i;
            break;
        }
    }
    if(elevator!= -1) {
        moveElevator(elevator, 1);
        passengers[passenger].floor = elevators[elevator].floor;
    }
}

void simulate(int time) {
    int i, j;
    for(i=0; i<NUM_PASSENGERS; i++) {
        if(passengers[i].floor!= passengers[i].destination) {
            movePassenger(i);
        }
        else {
            printf("Passenger %d reached destination %d\n", i, passengers[i].destination);
        }
    }
    for(i=0; i<NUM_FLOORS; i++) {
        if(elevators[i].direction == 1) {
            moveElevator(i, 1);
        }
        else if(elevators[i].direction == -1) {
            moveElevator(i, -1);
        }
    }
    for(i=0; i<NUM_PASSENGERS; i++) {
        if(passengers[i].floor!= passengers[i].destination) {
            movePassenger(i);
        }
    }
}

int main() {
    srand(time(NULL));
    initialize();
    int time = 0;
    while(time < MAX_WAIT_TIME) {
        simulate(time);
        time++;
    }
    return 0;
}