//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int direction;
    int speed;
    int waitTime;
    int destination;
} Elevator;

int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void printElevator(Elevator elevator) {
    printf("Elevator %d is at floor %d, moving %s at %d floors per second, and will wait for %d seconds.\n",
           elevator.floor, elevator.destination, elevator.direction == 1? "up" : "down", elevator.speed, elevator.waitTime);
}

int main() {
    srand(time(NULL));

    int numFloors = randInt(10, 20);
    int numElevators = randInt(2, 5);

    Elevator elevators[numElevators];

    for (int i = 0; i < numElevators; i++) {
        elevators[i].floor = randInt(0, numFloors - 1);
        elevators[i].destination = randInt(0, numFloors - 1);
        elevators[i].direction = randInt(0, 1);
        elevators[i].speed = randInt(1, 3);
        elevators[i].waitTime = randInt(1, 5);
    }

    while (1) {
        for (int i = 0; i < numElevators; i++) {
            printElevator(elevators[i]);
        }

        for (int i = 0; i < numElevators; i++) {
            if (elevators[i].direction == 1) {
                elevators[i].floor++;
            } else {
                elevators[i].floor--;
            }

            if (elevators[i].floor == elevators[i].destination) {
                elevators[i].direction = -elevators[i].direction;
            }
        }

        for (int i = 0; i < numElevators; i++) {
            elevators[i].waitTime--;
            if (elevators[i].waitTime == 0) {
                elevators[i].destination = randInt(0, numFloors - 1);
                elevators[i].direction = randInt(0, 1);
                elevators[i].speed = randInt(1, 3);
                elevators[i].waitTime = randInt(1, 5);
            }
        }

        sleep(1);
    }

    return 0;
}