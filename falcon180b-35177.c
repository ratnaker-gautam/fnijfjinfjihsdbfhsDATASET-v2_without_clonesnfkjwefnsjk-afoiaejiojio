//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 10
#define NUM_PLANES 5
#define NUM_DESTINATIONS 20
#define BAG_SIZE 50

typedef struct {
    int id;
    int conveyor;
    int plane;
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int conveyors[NUM_CONVEYORS];
int planes[NUM_PLANES];
int destinations[NUM_DESTINATIONS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].conveyor = -1;
        bags[i].plane = -1;
        bags[i].destination = -1;
        bags[i].status = 0;
    }
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i] = rand() % NUM_PLANES;
    }
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i] = rand() % NUM_DESTINATIONS;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = rand() % NUM_BAGS;
    }
}

void print_bags() {
    printf("Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d: %d %d %d %d\n", i, bags[i].id, bags[i].conveyor, bags[i].plane, bags[i].destination);
    }
}

void print_conveyors() {
    printf("Conveyors:\n");
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        printf("%d -> %d\n", i, conveyors[i]);
    }
}

void print_planes() {
    printf("Planes:\n");
    for (int i = 0; i < NUM_PLANES; i++) {
        printf("%d -> %d\n", i, planes[i]);
    }
}

void print_destinations() {
    printf("Destinations:\n");
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("%d -> %d\n", i, destinations[i]);
    }
}

int main() {
    init();
    print_bags();
    print_conveyors();
    print_planes();
    print_destinations();

    return 0;
}