//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: genius
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 5
#define MAX_PASSENGERS 100

typedef struct elevator {
    int floor;
    int direction;
    int num_passengers;
    int passengers[MAX_PASSENGERS];
} elevator;

typedef struct building {
    int num_floors;
    int num_elevators;
    elevator elevators[MAX_ELEVATORS];
} building;

void initialize_building(building *b) {
    b->num_floors = rand() % MAX_FLOORS + 1;
    b->num_elevators = rand() % MAX_ELEVATORS + 1;
    for (int i = 0; i < b->num_elevators; i++) {
        b->elevators[i].floor = rand() % b->num_floors;
        b->elevators[i].direction = rand() % 2;
        b->elevators[i].num_passengers = 0;
    }
}

void print_building(building *b) {
    printf("Building with %d floors and %d elevators:\n", b->num_floors, b->num_elevators);
    for (int i = 0; i < b->num_elevators; i++) {
        printf("Elevator %d: floor %d, direction %d, %d passengers\n", 
               i, b->elevators[i].floor, b->elevators[i].direction, b->elevators[i].num_passengers);
    }
}

void update_building(building *b) {
    for (int i = 0; i < b->num_elevators; i++) {
        if (b->elevators[i].direction == 1) {
            b->elevators[i].floor++;
            if (b->elevators[i].floor == b->num_floors) {
                b->elevators[i].direction = 0;
            }
        } else {
            b->elevators[i].floor--;
            if (b->elevators[i].floor == 0) {
                b->elevators[i].direction = 1;
            }
        }
    }
}

int main() {
    building b;
    initialize_building(&b);
    print_building(&b);
    for (int i = 0; i < 10; i++) {
        update_building(&b);
        print_building(&b);
    }
    return 0;
}