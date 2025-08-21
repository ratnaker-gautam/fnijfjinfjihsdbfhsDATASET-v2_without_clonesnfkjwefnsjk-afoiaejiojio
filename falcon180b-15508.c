//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_PLANES 5
#define NUM_BAGS_PER_PLANE 20
#define NUM_BAGS_PER_DESTINATION 10

typedef struct {
    int id;
    int destination;
    int plane;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];
int planes[NUM_PLANES];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].plane = -1;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = i + 1;
    }
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i] = i + 1;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("[%d] Destination: %d Plane: %d\n", bags[i].id, bags[i].destination, bags[i].plane);
    }
}

void print_destinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("[%d] Destination: %d\n", destinations[i], i + 1);
    }
}

void print_planes() {
    for (int i = 0; i < NUM_PLANES; i++) {
        printf("[%d] Plane: %d\n", planes[i], i + 1);
    }
}

int main() {
    initialize();
    print_bags();
    print_destinations();
    print_planes();
    return 0;
}