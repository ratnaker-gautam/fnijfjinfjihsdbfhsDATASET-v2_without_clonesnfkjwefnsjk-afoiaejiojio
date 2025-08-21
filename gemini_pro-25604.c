//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int destination;
} Passenger;

typedef struct {
    int floor;
    int direction;
    Passenger passengers[MAX_PASSENGERS];
} Elevator;

Elevator elevators[MAX_ELEVATORS];
Passenger passengers[MAX_PASSENGERS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_FLOORS; i++) {
        passengers[i].floor = rand() % MAX_FLOORS;
        passengers[i].destination = rand() % MAX_FLOORS;
    }
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = rand() % MAX_FLOORS;
        elevators[i].direction = rand() % 2;
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            elevators[i].passengers[j].floor = -1;
            elevators[i].passengers[j].destination = -1;
        }
    }
}

void update() {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        if (elevators[i].direction == 0) {
            elevators[i].floor--;
        } else {
            elevators[i].floor++;
        }
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            if (elevators[i].passengers[j].floor == elevators[i].floor) {
                elevators[i].passengers[j].floor = -1;
                elevators[i].passengers[j].destination = -1;
            }
        }
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            if (passengers[j].floor == elevators[i].floor && passengers[j].destination != elevators[i].floor) {
                elevators[i].passengers[j] = passengers[j];
                passengers[j].floor = -1;
                passengers[j].destination = -1;
            }
        }
    }
}

void draw() {
    for (int i = 0; i < MAX_FLOORS; i++) {
        printf("%d: ", i);
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            if (passengers[j].floor == i) {
                printf("P");
            }
        }
        for (int j = 0; j < MAX_ELEVATORS; j++) {
            if (elevators[j].floor == i) {
                printf("E");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    while (1) {
        update();
        draw();
    }
    return 0;
}