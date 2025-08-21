//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_DESTINATIONS 20
#define BAG_SIZE 50 // in kg

typedef struct {
    int flight_number;
    char origin[50];
    char destination[50];
    int num_bags;
} Flight;

typedef struct {
    int flight_number;
    int bag_number;
    char destination[50];
} Bag;

Flight flights[NUM_FLIGHTS];
Bag bags[NUM_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].origin, "Flight %d Origin", i + 1);
        sprintf(flights[i].destination, "Flight %d Destination", i + 1);
        flights[i].num_bags = rand() % (NUM_BAGS / NUM_FLIGHTS) + 1;
    }
}

void generate_bags() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_number = rand() % NUM_FLIGHTS + 1;
        bags[i].bag_number = i + 1;
        sprintf(bags[i].destination, "Bag %d Destination", i + 1);
    }
}

void print_flight(Flight flight) {
    printf("Flight %d: %s -> %s (%d bags)\n", flight.flight_number, flight.origin, flight.destination, flight.num_bags);
}

void print_bag(Bag bag) {
    printf("Bag %d for Flight %d: %s\n", bag.bag_number, bag.flight_number, bag.destination);
}

int main() {
    srand(time(NULL));

    generate_flights();
    generate_bags();

    printf("Flight Schedule:\n");
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        print_flight(flights[i]);
    }

    printf("\nBaggage Handling:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}