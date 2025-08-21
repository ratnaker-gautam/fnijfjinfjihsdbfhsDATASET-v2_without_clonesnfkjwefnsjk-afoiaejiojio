//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_PLANES 3

typedef struct bag {
    int id;
    int weight;
    int destination;
} bag;

typedef struct conveyor {
    int id;
    int speed;
    int capacity;
    bag* bags[NUM_BAGS];
} conveyor;

typedef struct plane {
    int id;
    int capacity;
    bag* bags[NUM_BAGS];
} plane;

void init_bags(bag* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 100;
        bags[i].destination = rand() % NUM_PLANES;
    }
}

void init_conveyors(conveyor* conveyors) {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].speed = rand() % 10;
        conveyors[i].capacity = rand() % 100;
        for (int j = 0; j < NUM_BAGS; j++) {
            conveyors[i].bags[j] = NULL;
        }
    }
}

void init_planes(plane* planes) {
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i].id = i;
        planes[i].capacity = rand() % 100;
        for (int j = 0; j < NUM_BAGS; j++) {
            planes[i].bags[j] = NULL;
        }
    }
}

void move_bags(conveyor* conveyors, plane* planes) {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor* conveyor = &conveyors[i];
        for (int j = 0; j < NUM_BAGS; j++) {
            bag* bag = conveyor->bags[j];
            if (bag != NULL) {
                if (bag->destination == planes[0].id) {
                    planes[0].bags[planes[0].capacity++] = bag;
                    conveyor->bags[j] = NULL;
                } else if (bag->destination == planes[1].id) {
                    planes[1].bags[planes[1].capacity++] = bag;
                    conveyor->bags[j] = NULL;
                } else if (bag->destination == planes[2].id) {
                    planes[2].bags[planes[2].capacity++] = bag;
                    conveyor->bags[j] = NULL;
                }
            }
        }
    }
}

void print_bags(bag* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: weight = %d, destination = %d\n",
               bags[i].id, bags[i].weight, bags[i].destination);
    }
}

void print_conveyors(conveyor* conveyors) {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        printf("Conveyor %d: speed = %d, capacity = %d\n",
               conveyors[i].id, conveyors[i].speed, conveyors[i].capacity);
        for (int j = 0; j < NUM_BAGS; j++) {
            bag* bag = conveyors[i].bags[j];
            if (bag != NULL) {
                printf("Bag %d: weight = %d, destination = %d\n",
                       bag->id, bag->weight, bag->destination);
            }
        }
    }
}

void print_planes(plane* planes) {
    for (int i = 0; i < NUM_PLANES; i++) {
        printf("Plane %d: capacity = %d\n",
               planes[i].id, planes[i].capacity);
        for (int j = 0; j < NUM_BAGS; j++) {
            bag* bag = planes[i].bags[j];
            if (bag != NULL) {
                printf("Bag %d: weight = %d, destination = %d\n",
                       bag->id, bag->weight, bag->destination);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    bag bags[NUM_BAGS];
    conveyor conveyors[NUM_CONVEYORS];
    plane planes[NUM_PLANES];
    init_bags(bags);
    init_conveyors(conveyors);
    init_planes(planes);
    move_bags(conveyors, planes);
    print_bags(bags);
    print_conveyors(conveyors);
    print_planes(planes);
    return 0;
}