//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10
#define MAX_BAG_COLORS 10
#define MAX_BAG_SIZES 10
#define MAX_BAG_DESTINATIONS 100

typedef struct {
    int bag_id;
    int flight_id;
    int bag_type;
    int bag_color;
    int bag_size;
    char destination[20];
} Bag;

typedef struct {
    int flight_id;
    char origin[20];
    char destination[20];
    int num_bags;
    Bag bags[MAX_BAGS];
} Flight;

void generate_random_bag(Bag* bag) {
    bag->bag_id = rand() % MAX_BAGS;
    bag->bag_type = rand() % MAX_BAG_TYPES;
    bag->bag_color = rand() % MAX_BAG_COLORS;
    bag->bag_size = rand() % MAX_BAG_SIZES;
    strcpy(bag->destination, "London");
}

void generate_random_flight(Flight* flight) {
    flight->flight_id = rand() % MAX_FLIGHTS;
    strcpy(flight->origin, "New York");
    strcpy(flight->destination, "London");
    flight->num_bags = rand() % MAX_BAGS;
    for (int i = 0; i < flight->num_bags; i++) {
        flight->bags[i].bag_id = i;
        generate_random_bag(&flight->bags[i]);
    }
}

void print_bag(Bag bag) {
    printf("Bag ID: %d\n", bag.bag_id);
    printf("Bag Type: %d\n", bag.bag_type);
    printf("Bag Color: %d\n", bag.bag_color);
    printf("Bag Size: %d\n", bag.bag_size);
    printf("Destination: %s\n", bag.destination);
}

void print_flight(Flight flight) {
    printf("Flight ID: %d\n", flight.flight_id);
    printf("Origin: %s\n", flight.origin);
    printf("Destination: %s\n", flight.destination);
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