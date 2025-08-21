//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 10
#define MAX_BAG_DESTINATIONS 50

typedef struct {
    int flight_number;
    int bag_type;
    int bag_size;
    char destination[50];
} Bag;

typedef struct {
    int num_bags;
    Bag bags[MAX_BAGS];
} Flight;

void generate_bag(Bag *bag) {
    bag->flight_number = rand() % MAX_FLIGHTS;
    bag->bag_type = rand() % MAX_BAG_TYPES;
    bag->bag_size = rand() % MAX_BAG_SIZES;
    strcpy(bag->destination, "Destination ");
    int length = strlen(bag->destination);
    for (int i = 0; i < 5; i++) {
        bag->destination[length + i] = '0' + rand() % 10;
    }
}

void print_bag(Bag bag) {
    printf("Flight number: %d\n", bag.flight_number);
    printf("Bag type: %d\n", bag.bag_type);
    printf("Bag size: %d\n", bag.bag_size);
    printf("Destination: %s\n", bag.destination);
}

void generate_flight(Flight *flight) {
    flight->num_bags = rand() % MAX_BAGS;
    for (int i = 0; i < flight->num_bags; i++) {
        Bag bag;
        generate_bag(&bag);
        flight->bags[i] = bag;
    }
}

void print_flight(Flight flight) {
    printf("Flight number: %d\n", flight.num_bags);
    for (int i = 0; i < flight.num_bags; i++) {
        print_bag(flight.bags[i]);
    }
}

int main() {
    srand(time(NULL));

    Flight flight;
    generate_flight(&flight);
    print_flight(flight);

    return 0;
}