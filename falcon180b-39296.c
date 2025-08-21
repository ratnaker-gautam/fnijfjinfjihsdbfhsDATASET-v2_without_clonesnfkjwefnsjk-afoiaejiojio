//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_DESTINATIONS 100
#define MAX_BAG_TYPES 10

typedef struct {
    int flight_number;
    char origin;
    char destination;
} Flight;

typedef struct {
    int flight_number;
    int destination;
    int bag_type;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].origin = 'A' + (rand() % 26);
        flights[i].destination = 'A' + (rand() % 26);
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
        bags[i].destination = flights[bags[i].flight_number - 1].destination;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
    }
}

void print_flight(Flight flight) {
    printf("Flight %d: %c -> %c\n", flight.flight_number, flight.origin, flight.destination);
}

void print_bag(Bag bag) {
    printf("Bag for flight %d, destination %c, type %d\n", bag.flight_number, bag.destination, bag.bag_type);
}

int main() {
    srand(time(NULL));

    generate_flights();
    generate_bags();

    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}