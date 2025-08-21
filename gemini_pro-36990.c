//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECKINS 10
#define NUM_FLIGHTS 5

typedef struct {
    int id;
    int weight;
    int destination;
    int flight;
} Bag;

typedef struct {
    int id;
    int num_bags;
    Bag *bags;
} Checkin;

typedef struct {
    int id;
    int num_bags;
    Bag *bags;
} Flight;

// Create a random bag
Bag create_bag() {
    Bag bag;
    bag.id = rand() % 1000;
    bag.weight = rand() % 50 + 1;
    bag.destination = rand() % NUM_FLIGHTS;
    bag.flight = rand() % NUM_FLIGHTS;
    return bag;
}

// Create a random checkin
Checkin create_checkin() {
    Checkin checkin;
    checkin.id = rand() % 1000;
    checkin.num_bags = rand() % 10 + 1;
    checkin.bags = malloc(sizeof(Bag) * checkin.num_bags);
    for (int i = 0; i < checkin.num_bags; i++) {
        checkin.bags[i] = create_bag();
    }
    return checkin;
}

// Create a random flight
Flight create_flight() {
    Flight flight;
    flight.id = rand() % 1000;
    flight.num_bags = rand() % 50 + 1;
    flight.bags = malloc(sizeof(Bag) * flight.num_bags);
    for (int i = 0; i < flight.num_bags; i++) {
        flight.bags[i] = create_bag();
    }
    return flight;
}

// Print a bag
void print_bag(Bag bag) {
    printf("Bag %d: weight %d, destination %d, flight %d\n", bag.id, bag.weight, bag.destination, bag.flight);
}

// Print a checkin
void print_checkin(Checkin checkin) {
    printf("Checkin %d: %d bags\n", checkin.id, checkin.num_bags);
    for (int i = 0; i < checkin.num_bags; i++) {
        print_bag(checkin.bags[i]);
    }
}

// Print a flight
void print_flight(Flight flight) {
    printf("Flight %d: %d bags\n", flight.id, flight.num_bags);
    for (int i = 0; i < flight.num_bags; i++) {
        print_bag(flight.bags[i]);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bags
    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i] = create_bag();
    }

    // Create the checkins
    Checkin checkins[NUM_CHECKINS];
    for (int i = 0; i < NUM_CHECKINS; i++) {
        checkins[i] = create_checkin();
    }

    // Create the flights
    Flight flights[NUM_FLIGHTS];
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i] = create_flight();
    }

    // Print the bags
    printf("Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    // Print the checkins
    printf("Checkins:\n");
    for (int i = 0; i < NUM_CHECKINS; i++) {
        print_checkin(checkins[i]);
    }

    // Print the flights
    printf("Flights:\n");
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        print_flight(flights[i]);
    }

    return 0;
}