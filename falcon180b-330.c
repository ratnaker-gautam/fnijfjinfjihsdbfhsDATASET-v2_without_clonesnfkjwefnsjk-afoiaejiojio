//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_ELEVATORS 5

typedef struct {
    int num;
    int dest;
} Passenger;

typedef struct {
    int num;
    int dest;
    int status;
} Elevator;

Elevator elevators[MAX_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

int num_passengers = 0;
int num_elevators = 0;

void add_passenger(int num, int dest) {
    if (num_passengers >= MAX_PASSENGERS) {
        printf("Sorry, elevator is full.\n");
        return;
    }
    passengers[num_passengers].num = num;
    passengers[num_passengers].dest = dest;
    num_passengers++;
}

void add_elevator() {
    if (num_elevators >= MAX_ELEVATORS) {
        printf("Sorry, no more elevators available.\n");
        return;
    }
    elevators[num_elevators].num = num_elevators + 1;
    elevators[num_elevators].dest = 0;
    elevators[num_elevators].status = 0;
    num_elevators++;
}

void move_elevator(int elevator_num, int dest) {
    elevators[elevator_num].dest = dest;
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].num = i + 1;
        elevators[i].dest = 0;
        elevators[i].status = 0;
    }
    num_elevators = MAX_ELEVATORS;

    for (i = 0; i < MAX_PASSENGERS; i++) {
        add_passenger(i + 1, rand() % MAX_FLOORS + 1);
    }

    while (num_passengers > 0) {
        for (i = 0; i < num_elevators; i++) {
            if (elevators[i].status == 0) {
                for (j = 0; j < num_passengers; j++) {
                    if (elevators[i].dest == passengers[j].dest) {
                        elevators[i].status = 1;
                        move_elevator(i, passengers[j].dest);
                        num_passengers--;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < num_elevators; i++) {
            if (elevators[i].status == 1) {
                elevators[i].status = 2;
            }
        }
        for (i = 0; i < num_elevators; i++) {
            if (elevators[i].status == 2) {
                elevators[i].status = 0;
            }
        }
    }

    return 0;
}