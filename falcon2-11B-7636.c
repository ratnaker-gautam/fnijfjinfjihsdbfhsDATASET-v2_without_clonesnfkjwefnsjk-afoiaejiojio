//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEVATORS 3
#define MAX_FLOORS 10
#define FLOOR_SIZE 10
#define MAX_PASSENGERS 10

typedef struct {
    int position;
    int floor;
    int passengers;
    int direction;
} elevator;

int main() {
    elevator elevators[MAX_ELEVATORS];

    int i;
    int j;
    int k;

    srand(time(NULL));

    for (i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].position = rand() % MAX_FLOORS;
        elevators[i].floor = rand() % MAX_FLOORS;
        elevators[i].passengers = rand() % MAX_PASSENGERS;
        elevators[i].direction = rand() % 2;
    }

    printf("Starting Simulation...\n");

    for (i = 0; i < MAX_ELEVATORS; i++) {
        printf("Elevator %d is on floor %d with %d passengers going %s\n", i+1, elevators[i].floor, elevators[i].passengers, (elevators[i].direction == 0? "up" : "down"));
    }

    while (1) {
        for (i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].floor == 0) {
                elevators[i].floor = MAX_FLOORS;
                elevators[i].passengers = 0;
            } else if (elevators[i].floor == MAX_FLOORS) {
                elevators[i].floor = 0;
                elevators[i].passengers = 0;
            } else if (elevators[i].direction == 0 && elevators[i].floor > 0) {
                elevators[i].floor--;
                elevators[i].passengers--;
            } else if (elevators[i].direction == 1 && elevators[i].floor < MAX_FLOORS) {
                elevators[i].floor++;
                elevators[i].passengers--;
            } else if (elevators[i].floor == elevators[i].position && elevators[i].passengers == 0) {
                elevators[i].direction = 1 - elevators[i].direction;
                elevators[i].position = rand() % MAX_FLOORS;
                elevators[i].passengers = rand() % MAX_PASSENGERS;
            } else if (elevators[i].floor == elevators[i].position && elevators[i].passengers > 0) {
                elevators[i].direction = 1 - elevators[i].direction;
                elevators[i].passengers--;
            }
        }

        for (i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].floor!= elevators[i].position) {
                printf("Elevator %d is going to floor %d with %d passengers going %s\n", i+1, elevators[i].floor, elevators[i].passengers, (elevators[i].direction == 0? "up" : "down"));
            }
        }
    }

    return 0;
}