//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_DESTINATIONS 50
#define MAX_BAG_TYPES 5
#define MAX_BAG_COLORS 10
#define MAX_BAG_SIZES 5
#define MAX_BAG_WEIGHTS 10

typedef struct {
    int id;
    int flight_id;
    char destination[50];
    int bag_type;
    int bag_color;
    int bag_size;
    int bag_weight;
} Bag;

typedef struct {
    int id;
    int num_bags;
    Bag bags[MAX_BAGS];
} Flight;

void generate_random_bag(Bag *bag) {
    bag->id = rand() % MAX_BAGS;
    bag->flight_id = rand() % MAX_FLIGHTS;
    bag->destination[0] = '\0';
    bag->bag_type = rand() % MAX_BAG_TYPES;
    bag->bag_color = rand() % MAX_BAG_COLORS;
    bag->bag_size = rand() % MAX_BAG_SIZES;
    bag->bag_weight = rand() % MAX_BAG_WEIGHTS;
}

void print_bag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Flight ID: %d\n", bag.flight_id);
    printf("Destination: %s\n", bag.destination);
    printf("Bag Type: %d\n", bag.bag_type);
    printf("Bag Color: %d\n", bag.bag_color);
    printf("Bag Size: %d\n", bag.bag_size);
    printf("Bag Weight: %d\n", bag.bag_weight);
}

void generate_random_flight(Flight *flight) {
    flight->id = rand() % MAX_FLIGHTS;
    flight->num_bags = rand() % MAX_BAGS;
    for (int i = 0; i < flight->num_bags; i++) {
        generate_random_bag(&flight->bags[i]);
    }
}

void print_flight(Flight flight) {
    printf("Flight ID: %d\n", flight.id);
    printf("Number of Bags: %d\n", flight.num_bags);
    for (int i = 0; i < flight.num_bags; i++) {
        print_bag(flight.bags[i]);
    }
}

int main() {
    srand(time(NULL));
    Flight flight;
    generate_random_flight(&flight);
    print_flight(flight);
    return 0;
}