//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_FLOORS 5
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int passenger;
    int direction;
    int max_passengers;
} Passenger;

int main() {
    srand(time(0));

    Passenger passengers[MAX_PASSENGERS];
    int nPassengers = 0;

    int currentFloor = 1;
    int currentPassengers = 0;

    while(nPassengers < MAX_PASSENGERS) {
        int floor = rand() % MAX_FLOORS;
        if(floor!= currentFloor) {
            currentPassengers = 0;
            currentFloor = floor;
        }
        if(currentPassengers < MAX_PASSENGERS) {
            passengers[nPassengers].floor = floor;
            passengers[nPassengers].passenger = 1;
            passengers[nPassengers].direction = 0;
            passengers[nPassengers].max_passengers = 1;
            nPassengers++;
            currentPassengers++;
        }
    }

    printf("Elevator Simulation\n");
    printf("Current floor: %d\n", currentFloor);
    printf("Passengers waiting: %d\n", currentPassengers);

    for(int i = 0; i < nPassengers; i++) {
        printf("Passenger %d entered the elevator on floor %d\n", i+1, passengers[i].floor);
        printf("Passenger %d requested destination floor %d\n", i+1, passengers[i].floor + passengers[i].direction);
        passengers[i].direction = passengers[i].direction == 0? -1 : 1;
        passengers[i].max_passengers = passengers[i].max_passengers == 0? 0 : 1;
    }

    for(int i = 0; i < nPassengers; i++) {
        printf("Passenger %d arrived at floor %d\n", i+1, passengers[i].floor);
        if(passengers[i].max_passengers == 0) {
            passengers[i].max_passengers = passengers[i].passenger;
            passengers[i].passenger = 0;
            printf("Passenger %d left the elevator\n", i+1);
        } else {
            passengers[i].passenger = passengers[i].passenger == 0? 0 : 1;
            printf("Passenger %d arrived at floor %d\n", i+1, passengers[i].floor + passengers[i].direction);
            passengers[i].direction = passengers[i].direction == 0? -1 : 1;
            passengers[i].max_passengers = passengers[i].max_passengers == 0? 0 : 1;
        }
    }

    return 0;
}