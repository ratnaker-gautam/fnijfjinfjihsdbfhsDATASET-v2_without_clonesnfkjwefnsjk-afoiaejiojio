//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 5
#define NUM_BAGGAGE_CLAIM_BELTS 3

// Baggage handling system entities
struct Bag {
    int id;
    int weight;
    int destination;
};

struct CheckInCounter {
    int id;
    int queue_length;
    struct Bag *queue[NUM_BAGS];
};

struct BaggageClaimBelt {
    int id;
    int num_bags;
    struct Bag *bags[NUM_BAGS];
};

// Simulation engine
void simulate(struct Bag *bags, struct CheckInCounter *checkin_counters, struct BaggageClaimBelt *baggage_claim_belts) {
    // Initialize the simulation
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 50;
        bags[i].destination = rand() % NUM_BAGGAGE_CLAIM_BELTS;
    }

    for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
        checkin_counters[i].id = i;
        checkin_counters[i].queue_length = 0;
    }

    for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
        baggage_claim_belts[i].id = i;
        baggage_claim_belts[i].num_bags = 0;
    }

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Check in bags
        for (int i = 0; i < NUM_BAGS; i++) {
            if (checkin_counters[bags[i].destination].queue_length < NUM_BAGS) {
                checkin_counters[bags[i].destination].queue[checkin_counters[bags[i].destination].queue_length++] = &bags[i];
            }
        }

        // Process check in queues
        for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
            if (checkin_counters[i].queue_length > 0) {
                // Remove the first bag from the queue
                struct Bag *bag = checkin_counters[i].queue[0];
                for (int j = 0; j < checkin_counters[i].queue_length - 1; j++) {
                    checkin_counters[i].queue[j] = checkin_counters[i].queue[j + 1];
                }
                checkin_counters[i].queue_length--;

                // Send the bag to the baggage claim belt
                baggage_claim_belts[bag->destination].bags[baggage_claim_belts[bag->destination].num_bags++] = bag;
            }
        }

        // Process baggage claim belts
        for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
            if (baggage_claim_belts[i].num_bags > 0) {
                // Remove the first bag from the belt
                struct Bag *bag = baggage_claim_belts[i].bags[0];
                for (int j = 0; j < baggage_claim_belts[i].num_bags - 1; j++) {
                    baggage_claim_belts[i].bags[j] = baggage_claim_belts[i].bags[j + 1];
                }
                baggage_claim_belts[i].num_bags--;

                // Deliver the bag to the passenger
                printf("Bag %d delivered to passenger at belt %d\n", bag->id, i);
            }
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the baggage handling system entities
    struct Bag bags[NUM_BAGS];
    struct CheckInCounter checkin_counters[NUM_CHECK_IN_COUNTERS];
    struct BaggageClaimBelt baggage_claim_belts[NUM_BAGGAGE_CLAIM_BELTS];

    // Run the simulation
    simulate(bags, checkin_counters, baggage_claim_belts);

    return 0;
}