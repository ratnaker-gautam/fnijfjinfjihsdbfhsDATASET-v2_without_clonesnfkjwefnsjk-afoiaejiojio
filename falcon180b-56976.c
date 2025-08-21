//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_PLANES 50
#define MAX_BAG_TYPES 10
#define MAX_BAG_COLORS 20

typedef struct {
    int id;
    int weight;
    int value;
    int destination;
    int plane_id;
    int status;
} Bag;

typedef struct {
    int id;
    int capacity;
    int num_bags;
    int num_checked_bags;
    int num_carry_on_bags;
} Plane;

typedef struct {
    int id;
    int num_planes;
    int num_checked_bags;
    int num_carry_on_bags;
} Airport;

int main() {
    srand(time(NULL));

    Airport airport = {0};
    airport.id = rand() % 1000 + 1;

    for (int i = 0; i < MAX_PLANES; i++) {
        Plane plane = {0};
        plane.id = rand() % 1000 + 1;
        plane.capacity = rand() % 1000 + 1;
        airport.num_planes++;
        airport.num_checked_bags += plane.capacity;

        for (int j = 0; j < plane.capacity; j++) {
            Bag bag = {0};
            bag.id = rand() % 1000 + 1;
            bag.weight = rand() % 50 + 1;
            bag.value = rand() % 1000 + 1;
            bag.destination = rand() % 1000 + 1;
            bag.plane_id = plane.id;
            bag.status = 0;

            if (j < plane.capacity / 2) {
                bag.status = 1;
                airport.num_checked_bags++;
            } else {
                airport.num_carry_on_bags++;
            }

            plane.num_bags++;
        }

        airport.num_checked_bags += plane.num_bags / 2;
        airport.num_carry_on_bags += plane.num_bags / 2;
    }

    printf("Welcome to the %dth Airport!\n", airport.id);
    printf("Number of planes: %d\n", airport.num_planes);
    printf("Number of checked bags: %d\n", airport.num_checked_bags);
    printf("Number of carry-on bags: %d\n", airport.num_carry_on_bags);

    return 0;
}