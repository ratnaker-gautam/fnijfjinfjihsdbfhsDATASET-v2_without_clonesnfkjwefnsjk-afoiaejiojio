//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_CAROUSELS 3
#define MAX_WAIT_TIME 10
#define MIN_WAIT_TIME 1

// Baggage struct
typedef struct Baggage {
    int id;
    int checkin_counter;
    int baggage_claim_carousel;
    int wait_time;
} Baggage;

// Airport struct
typedef struct Airport {
    Baggage bags[NUM_BAGS];
    int checkin_counters[NUM_CHECKIN_COUNTERS];
    int baggage_claim_carousels[NUM_BAGGAGE_CLAIM_CAROUSELS];
} Airport;

// Initialize the airport
void initialize_airport(Airport *airport) {
    // Initialize the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        airport->bags[i].id = i;
        airport->bags[i].checkin_counter = -1;
        airport->bags[i].baggage_claim_carousel = -1;
        airport->bags[i].wait_time = -1;
    }

    // Initialize the checkin counters
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        airport->checkin_counters[i] = 0;
    }

    // Initialize the baggage claim carousels
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_CAROUSELS; i++) {
        airport->baggage_claim_carousels[i] = 0;
    }
}

// Check in a bag
void checkin_bag(Airport *airport, Baggage *baggage) {
    // Find an available checkin counter
    int checkin_counter = -1;
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        if (airport->checkin_counters[i] == 0) {
            checkin_counter = i;
            break;
        }
    }

    // If no checkin counter is available, wait for one to become available
    if (checkin_counter == -1) {
        checkin_counter = rand() % NUM_CHECKIN_COUNTERS;
        while (airport->checkin_counters[checkin_counter] != 0) {
            checkin_counter = rand() % NUM_CHECKIN_COUNTERS;
        }
    }

    // Check in the bag
    baggage->checkin_counter = checkin_counter;
    airport->checkin_counters[checkin_counter]++;

    // Generate a random wait time for the bag
    baggage->wait_time = rand() % (MAX_WAIT_TIME - MIN_WAIT_TIME + 1) + MIN_WAIT_TIME;
}

// Claim a bag
void claim_bag(Airport *airport, Baggage *baggage) {
    // Find the baggage claim carousel for the bag
    int baggage_claim_carousel = -1;
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_CAROUSELS; i++) {
        if (airport->baggage_claim_carousels[i] == baggage->checkin_counter) {
            baggage_claim_carousel = i;
            break;
        }
    }

    // If the baggage claim carousel is not available, wait for it to become available
    if (baggage_claim_carousel == -1) {
        baggage_claim_carousel = rand() % NUM_BAGGAGE_CLAIM_CAROUSELS;
        while (airport->baggage_claim_carousels[baggage_claim_carousel] != baggage->checkin_counter) {
            baggage_claim_carousel = rand() % NUM_BAGGAGE_CLAIM_CAROUSELS;
        }
    }

    // Claim the bag
    baggage->baggage_claim_carousel = baggage_claim_carousel;
    airport->baggage_claim_carousels[baggage_claim_carousel]++;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the airport
    Airport airport;
    initialize_airport(&airport);

    // Check in the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        checkin_bag(&airport, &airport.bags[i]);
    }

    // Wait for the bags to be checked in
    for (int i = 0; i < NUM_BAGS; i++) {
        while (airport.bags[i].wait_time > 0) {
            airport.bags[i].wait_time--;
        }
    }

    // Claim the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        claim_bag(&airport, &airport.bags[i]);
    }

    // Print the results
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Checkin counter %d, Baggage claim carousel %d, Wait time %d\n", airport.bags[i].id, airport.bags[i].checkin_counter, airport.bags[i].baggage_claim_carousel, airport.bags[i].wait_time);
    }

    return 0;
}