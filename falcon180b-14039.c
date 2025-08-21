//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_DESTINATIONS 20

typedef struct {
    int id;
    char destination[20];
} Bag;

typedef struct {
    int id;
    int num_bags;
    Bag bags[MAX_BAGS];
} Plane;

typedef struct {
    int id;
    int num_planes;
    Plane planes[MAX_PLANES];
} Airport;

void generate_random_bag(Bag *bag) {
    bag->id = rand() % MAX_BAGS;
    sprintf(bag->destination, "Destination %d", bag->id);
}

void generate_random_plane(Plane *plane) {
    plane->id = rand() % MAX_PLANES;
    plane->num_bags = rand() % MAX_BAGS;
    for (int i = 0; i < plane->num_bags; i++) {
        generate_random_bag(&plane->bags[i]);
    }
}

void generate_random_airport(Airport *airport) {
    airport->id = rand() % MAX_PLANES;
    airport->num_planes = rand() % MAX_PLANES;
    for (int i = 0; i < airport->num_planes; i++) {
        generate_random_plane(&airport->planes[i]);
    }
}

void print_bag(Bag bag) {
    printf("ID: %d\nDestination: %s\n", bag.id, bag.destination);
}

void print_plane(Plane plane) {
    printf("ID: %d\nNumber of bags: %d\n", plane.id, plane.num_bags);
    for (int i = 0; i < plane.num_bags; i++) {
        print_bag(plane.bags[i]);
    }
}

void print_airport(Airport airport) {
    printf("ID: %d\nNumber of planes: %d\n", airport.id, airport.num_planes);
    for (int i = 0; i < airport.num_planes; i++) {
        print_plane(airport.planes[i]);
    }
}

int main() {
    srand(time(NULL));

    Airport airport;
    generate_random_airport(&airport);
    printf("Welcome to the baggage handling system of Airport %d!\n", airport.id);
    print_airport(airport);

    return 0;
}