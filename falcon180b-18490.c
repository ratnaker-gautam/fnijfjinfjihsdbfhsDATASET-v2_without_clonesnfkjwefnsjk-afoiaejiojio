//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WAIT_TIME 10

// Struct to represent a bag
typedef struct {
    int destination;
    int wait_time;
    int time_left;
} Bag;

// Function to initialize a bag with a random destination and wait time
void init_bag(Bag *bag) {
    bag->destination = rand() % NUM_DESTINATIONS;
    bag->wait_time = rand() % MAX_BAG_WAIT_TIME + 1;
    bag->time_left = bag->wait_time;
}

// Function to decrement the wait time for a bag
void decrement_time(Bag *bag) {
    if (bag->time_left > 0) {
        bag->time_left--;
    }
}

// Function to print the contents of a bag
void print_bag(Bag bag) {
    printf("Bag going to destination %d with %d seconds left\n", bag.destination, bag.time_left);
}

// Function to simulate the baggage handling system
void baggage_handling_system() {
    Bag bags[NUM_BAGS];

    // Initialize all bags
    for (int i = 0; i < NUM_BAGS; i++) {
        init_bag(&bags[i]);
    }

    // Simulate the baggage handling system
    int current_bag = 0;
    while (current_bag < NUM_BAGS) {
        print_bag(bags[current_bag]);
        decrement_time(&bags[current_bag]);

        // Check if the bag has reached its destination
        if (bags[current_bag].time_left == 0) {
            printf("Bag reached destination %d\n", bags[current_bag].destination);
            current_bag++;
        } else {
            current_bag++;
        }
    }
}

int main() {
    srand(time(NULL));
    baggage_handling_system();
    return 0;
}