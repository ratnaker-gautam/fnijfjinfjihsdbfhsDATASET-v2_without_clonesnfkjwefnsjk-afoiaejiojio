//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_DESTINATIONS 5
#define NUM_VEHICLES 3

enum {
    RED,
    BLUE,
    GREEN
};

typedef struct {
    int id;
    char color;
    int capacity;
} Vehicle;

typedef struct {
    int id;
    char destination;
} Destination;

Vehicle vehicles[NUM_VEHICLES];
Destination destinations[NUM_DESTINATIONS];

void init_vehicles() {
    int i;
    srand(time(NULL));

    for (i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].color = rand() % 3 == 0? RED : BLUE;
        vehicles[i].capacity = rand() % 6 + 1;
    }
}

void init_destinations() {
    int i;

    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i].id = i + 1;
        destinations[i].destination = 'A' + i;
    }
}

void print_vehicle(Vehicle v) {
    printf("Vehicle %d (%c): %d bags\n", v.id, v.color == RED? 'R' : v.color == BLUE? 'B' : 'G', v.capacity);
}

void print_destination(Destination d) {
    printf("Destination %d: %c\n", d.id, d.destination);
}

int main() {
    int i, j;

    init_vehicles();
    init_destinations();

    printf("Vehicles:\n");
    for (i = 0; i < NUM_VEHICLES; i++) {
        print_vehicle(vehicles[i]);
    }

    printf("\nDestinations:\n");
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        print_destination(destinations[i]);
    }

    return 0;
}