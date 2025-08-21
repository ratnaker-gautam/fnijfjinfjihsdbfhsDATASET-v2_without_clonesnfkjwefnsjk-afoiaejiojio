//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct Elevator{
    int currentFloor;
    int targetFloor;
    int direction;
};

void moveElevator(struct Elevator* elevator, int floors){
    if(elevator->currentFloor == elevator->targetFloor){
        elevator->direction = 0;
    }
    else if(elevator->direction == 1 && elevator->currentFloor > elevator->targetFloor){
        elevator->currentFloor--;
    }
    else if(elevator->direction == -1 && elevator->currentFloor < elevator->targetFloor){
        elevator->currentFloor++;
    }
}

void requestElevator(struct Elevator* elevator, int floors, int requestFloor){
    if(elevator->currentFloor == requestFloor){
        printf("Elevator arrived at floor %d\n", requestFloor);
    }
    else if(elevator->currentFloor > requestFloor && elevator->direction == 1){
        printf("Elevator is going up. Please wait...\n");
    }
    else if(elevator->currentFloor < requestFloor && elevator->direction == -1){
        printf("Elevator is going down. Please wait...\n");
    }
    else{
        elevator->targetFloor = requestFloor;
        elevator->direction = (requestFloor - elevator->currentFloor) / abs(requestFloor - elevator->currentFloor);
    }
}

void main(){
    srand(time(NULL));
    int floors = rand() % 21 + 10;
    struct Elevator elevator;
    elevator.currentFloor = 1;
    elevator.targetFloor = 1;
    elevator.direction = 0;

    int request;
    printf("Welcome to the %d-story building!\n", floors);

    while(1){
        system("clear");
        printf("Current floor: %d\n", elevator.currentFloor);

        request = rand() % floors + 1;
        requestElevator(&elevator, floors, request);

        moveElevator(&elevator, floors);

        if(elevator.currentFloor == elevator.targetFloor){
            printf("Arrived at floor %d\n", elevator.targetFloor);
        }

        usleep(500000);
    }
}