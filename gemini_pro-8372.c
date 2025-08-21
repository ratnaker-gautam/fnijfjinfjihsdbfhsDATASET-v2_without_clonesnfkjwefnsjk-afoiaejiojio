//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
    int passengers;
};

struct building {
    struct elevator elevators[MAX_ELEVATORS];
    int floors[MAX_FLOORS];
};

void init_building(struct building *building) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        building->floors[i] = 0;
    }

    for (int i = 0; i < MAX_ELEVATORS; i++) {
        building->elevators[i].current_floor = 0;
        building->elevators[i].destination_floor = 0;
        building->elevators[i].direction = 1;
        building->elevators[i].passengers = 0;
    }
}

void print_building(struct building *building) {
    printf("---------------------------------------\n");
    for (int i = MAX_FLOORS - 1; i >= 0; i--) {
        printf("| ");
        for (int j = 0; j < MAX_ELEVATORS; j++) {
            if (building->elevators[j].current_floor == i) {
                printf("E%d ", j);
            } else {
                printf("  ");
            }
        }
        printf("| %d\n", building->floors[i]);
    }
    printf("---------------------------------------\n");
}

void move_elevators(struct building *building) {
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        if (building->elevators[i].destination_floor == building->elevators[i].current_floor) {
            if (building->floors[building->elevators[i].current_floor] > 0) {
                building->floors[building->elevators[i].current_floor]--;
                building->elevators[i].passengers++;
            } else {
                building->elevators[i].destination_floor = rand() % MAX_FLOORS;
            }
        } else {
            if (building->elevators[i].current_floor < building->elevators[i].destination_floor) {
                building->elevators[i].current_floor++;
            } else {
                building->elevators[i].current_floor--;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct building building;
    init_building(&building);

    for (int i = 0; i < 1000; i++) {
        move_elevators(&building);
        print_building(&building);
    }

    return 0;
}