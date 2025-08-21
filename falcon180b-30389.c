//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_PLANES 100
#define MAX_CONVEYORS 50

typedef struct {
    int plane_id;
    int conveyor_id;
    int status;
} Bag;

typedef struct {
    int num_bags;
    int num_conveyors;
    int num_planes;
} Airport;

void init_airport(Airport *airport) {
    srand(time(NULL));
    airport->num_bags = rand() % MAX_BAGS + 1;
    airport->num_conveyors = rand() % MAX_CONVEYORS + 1;
    airport->num_planes = rand() % MAX_PLANES + 1;
}

void print_airport(Airport *airport) {
    printf("Number of bags: %d\n", airport->num_bags);
    printf("Number of conveyors: %d\n", airport->num_conveyors);
    printf("Number of planes: %d\n", airport->num_planes);
}

void print_bag(Bag *bag) {
    printf("Plane ID: %d\n", bag->plane_id);
    printf("Conveyor ID: %d\n", bag->conveyor_id);
    printf("Status: %s\n", bag->status? "On conveyor" : "On plane");
}

void process_bag(Bag *bag, Airport *airport) {
    if (bag->status) {
        printf("Bag %d is on conveyor %d\n", bag->plane_id, bag->conveyor_id);
    } else {
        printf("Bag %d is on plane %d\n", bag->plane_id, bag->plane_id);
    }
}

int main() {
    Airport airport;
    init_airport(&airport);
    print_airport(&airport);

    Bag bags[MAX_BAGS];
    for (int i = 0; i < airport.num_bags; i++) {
        bags[i].plane_id = rand() % airport.num_planes + 1;
        bags[i].conveyor_id = rand() % airport.num_conveyors + 1;
        bags[i].status = rand() % 2;
    }

    for (int i = 0; i < airport.num_bags; i++) {
        process_bag(&bags[i], &airport);
    }

    return 0;
}