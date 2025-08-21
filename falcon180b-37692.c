//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLIGHTS 50
#define MAX_BAGS 10000
#define MAX_BAG_TYPES 10
#define MAX_VEHICLES 20
#define MAX_VEHICLE_TYPES 5

enum {
    LIGHT_BAG = 0,
    HEAVY_BAG = 1,
    FRAGILE_BAG = 2,
    BULKY_BAG = 3,
    SPECIAL_BAG = 4,
    NUM_BAG_TYPES = 5
};

enum {
    SMALL_VEHICLE = 0,
    MEDIUM_VEHICLE = 1,
    LARGE_VEHICLE = 2,
    SPECIAL_VEHICLE = 3,
    NUM_VEHICLE_TYPES = 4
};

struct flight {
    int id;
    int num_bags;
};

struct bag {
    int id;
    int type;
    int weight;
};

struct vehicle {
    int id;
    int type;
    int capacity;
};

void init_flights(struct flight *flights, int num_flights) {
    for (int i = 0; i < num_flights; i++) {
        flights[i].id = i + 1;
        flights[i].num_bags = rand() % 20 + 1;
    }
}

void init_bags(struct bag *bags, int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].id = i + 1;
        bags[i].type = rand() % NUM_BAG_TYPES;
        bags[i].weight = rand() % 101;
    }
}

void init_vehicles(struct vehicle *vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].type = rand() % NUM_VEHICLE_TYPES;
        vehicles[i].capacity = rand() % 101;
    }
}

void print_flight(struct flight flight) {
    printf("Flight %d has %d bags\n", flight.id, flight.num_bags);
}

void print_bag(struct bag bag) {
    printf("Bag %d is of type %d and weighs %d kg\n", bag.id, bag.type, bag.weight);
}

void print_vehicle(struct vehicle vehicle) {
    printf("Vehicle %d is of type %d and has a capacity of %d kg\n", vehicle.id, vehicle.type, vehicle.capacity);
}

int main() {
    srand(time(0));

    struct flight flights[MAX_FLIGHTS];
    init_flights(flights, 10);

    struct bag bags[MAX_BAGS];
    init_bags(bags, 1000);

    struct vehicle vehicles[MAX_VEHICLES];
    init_vehicles(vehicles, 20);

    int i, j, k;
    for (i = 0; i < 10; i++) {
        printf("Flight %d:\n", flights[i].id);
        for (j = 0; j < flights[i].num_bags; j++) {
            printf("Bag %d:\n", bags[j].id);
            for (k = 0; k < NUM_VEHICLE_TYPES; k++) {
                if (vehicles[k].capacity >= bags[j].weight) {
                    printf("Can be loaded onto vehicle %d\n", vehicles[k].id);
                }
            }
        }
    }

    return 0;
}