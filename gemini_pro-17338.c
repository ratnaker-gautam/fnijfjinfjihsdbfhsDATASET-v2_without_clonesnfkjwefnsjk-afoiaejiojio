//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_CHECKIN_COUNTERS 10

typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

typedef struct {
    int id;
    int capacity;
    int num_bags;
    Bag** bags;
} Flight;

typedef struct {
    int id;
    int num_counters;
    Flight** flights;
} CheckinCounter;

typedef struct {
    int num_bags;
    Bag** bags;
} BaggageClaim;

void print_bag(Bag* bag) {
    printf("Bag %d: weight = %d, destination = %d\n", bag->id, bag->weight, bag->destination);
}

void print_flight(Flight* flight) {
    printf("Flight %d: capacity = %d, num_bags = %d\n", flight->id, flight->capacity, flight->num_bags);
    for (int i = 0; i < flight->num_bags; i++) {
        print_bag(flight->bags[i]);
    }
}

void print_checkin_counter(CheckinCounter* counter) {
    printf("Checkin counter %d: num_counters = %d\n", counter->id, counter->num_counters);
    for (int i = 0; i < counter->num_counters; i++) {
        print_flight(counter->flights[i]);
    }
}

void print_baggage_claim(BaggageClaim* claim) {
    printf("Baggage claim: num_bags = %d\n", claim->num_bags);
    for (int i = 0; i < claim->num_bags; i++) {
        print_bag(claim->bags[i]);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the airport
    Bag bags[MAX_BAGS];
    Flight flights[MAX_FLIGHTS];
    CheckinCounter checkin_counters[MAX_CHECKIN_COUNTERS];
    BaggageClaim baggage_claim;

    // Generate the bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = rand() % MAX_FLIGHTS;
    }

    // Generate the flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i;
        flights[i].capacity = rand() % 200 + 1;
        flights[i].num_bags = 0;
        flights[i].bags = malloc(sizeof(Bag*) * flights[i].capacity);
    }

    // Generate the checkin counters
    for (int i = 0; i < MAX_CHECKIN_COUNTERS; i++) {
        checkin_counters[i].id = i;
        checkin_counters[i].num_counters = rand() % 5 + 1;
        checkin_counters[i].flights = malloc(sizeof(Flight*) * checkin_counters[i].num_counters);
    }

    // Assign the flights to the checkin counters
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        int counter_id = rand() % MAX_CHECKIN_COUNTERS;
        checkin_counters[counter_id].flights[checkin_counters[counter_id].num_counters] = &flights[i];
        checkin_counters[counter_id].num_counters++;
    }

    // Check in the bags
    for (int i = 0; i < MAX_BAGS; i++) {
        int counter_id = rand() % MAX_CHECKIN_COUNTERS;
        int flight_id = bags[i].destination;
        Flight* flight = checkin_counters[counter_id].flights[flight_id];

        if (flight->num_bags < flight->capacity) {
            flight->bags[flight->num_bags] = &bags[i];
            flight->num_bags++;
        } else {
            // The flight is full, so the bag must be placed on the baggage claim
            baggage_claim.bags[baggage_claim.num_bags] = &bags[i];
            baggage_claim.num_bags++;
        }
    }

    // Print the airport
    printf("Airport:\n");
    for (int i = 0; i < MAX_CHECKIN_COUNTERS; i++) {
        print_checkin_counter(&checkin_counters[i]);
    }
    print_baggage_claim(&baggage_claim);

    return 0;
}