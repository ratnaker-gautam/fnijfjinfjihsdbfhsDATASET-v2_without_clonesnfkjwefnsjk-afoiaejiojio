//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100

// Types of bags
typedef enum {
    NORMAL,
    FRAGILE,
    OVERWEIGHT
} bag_type;

// Baggage
typedef struct {
    int id;
    bag_type type;
    double weight;
} baggage;

// Baggage conveyor
typedef struct {
    baggage bags[MAX_BAGS];
    int count;
} conveyor;

// Airport baggage handling simulation
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create baggage conveyor
    conveyor conveyor;
    conveyor.count = 0;

    // Generate random bags
    for (int i = 0; i < MAX_BAGS; i++) {
        baggage bag;
        bag.id = i;
        bag.type = rand() % 3;
        bag.weight = (double)rand() / RAND_MAX * 100;

        // Add bag to conveyor
        conveyor.bags[conveyor.count++] = bag;
    }

    // Simulate baggage handling
    while (conveyor.count > 0) {
        // Get next bag
        baggage bag = conveyor.bags[conveyor.count - 1];
        conveyor.count--;

        // Handle bag
        switch (bag.type) {
            case NORMAL:
                printf("Handling normal bag %d\n", bag.id);
                break;
            case FRAGILE:
                printf("Handling fragile bag %d\n", bag.id);
                break;
            case OVERWEIGHT:
                printf("Handling overweight bag %d\n", bag.id);
                break;
        }

        // Simulate delay for handling bag
        sleep(rand() % 5);
    }

    // All bags handled
    printf("All bags handled successfully!\n");

    return 0;
}