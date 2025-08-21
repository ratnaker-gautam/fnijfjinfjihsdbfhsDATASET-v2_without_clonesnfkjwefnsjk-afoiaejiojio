//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYOR_BELTS 10
#define NUM_CAROUSELS 5
#define NUM_DESTINATIONS 20
#define BAG_SIZE 10
#define BELT_SPEED 1
#define CAROUSEL_SPEED 2
#define DESTINATION_SPEED 3

typedef struct {
    int id;
    int destination;
    int conveyor_belt;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int conveyor_belts[NUM_CONVEYOR_BELTS];
int carousels[NUM_CAROUSELS];
int destinations[NUM_DESTINATIONS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_CONVEYOR_BELTS; i++) {
        conveyor_belts[i] = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = rand() % NUM_DESTINATIONS;
    }
}

void move_bag(Bag *bag) {
    if (bag->conveyor_belt == bag->destination) {
        printf("Bag %d has reached destination %d via conveyor belt %d\n", bag->id, bag->destination, bag->conveyor_belt);
        bag->conveyor_belt = -1;
    } else if (bag->carousel == bag->destination) {
        printf("Bag %d has reached destination %d via carousel %d\n", bag->id, bag->destination, bag->carousel);
        bag->carousel = -1;
    } else {
        if (bag->conveyor_belt == -1 && bag->carousel == -1) {
            bag->conveyor_belt = bag->destination;
        } else if (bag->conveyor_belt == -1) {
            bag->carousel = bag->destination;
        }
    }
}

void move_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        move_bag(&bags[i]);
    }
}

int main() {
    init();
    while (1) {
        move_bags();
        usleep(10000);
    }
    return 0;
}