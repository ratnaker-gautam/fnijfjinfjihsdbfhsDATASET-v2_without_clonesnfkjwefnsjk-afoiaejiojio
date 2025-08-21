//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags and conveyor belts
#define NUM_BAGS 50
#define NUM_CONVEYOR_BELTS 5

// Define the maximum weight a bag can hold
#define MAX_BAG_WEIGHT 50

// Define the structure of a bag
typedef struct {
    int weight;
    int conveyor_belt;
} Bag;

// Initialize random seed
void init_random_seed() {
    srand(time(NULL));
}

// Generate a random weight for a bag
int generate_random_weight() {
    return rand() % MAX_BAG_WEIGHT + 1;
}

// Print the contents of a bag
void print_bag(Bag bag) {
    printf("Bag weight: %d kg\n", bag.weight);
    printf("Conveyor belt: %d\n", bag.conveyor_belt);
    printf("\n");
}

// Move a bag from one conveyor belt to another
void move_bag(Bag* bag, int from_belt, int to_belt) {
    printf("Moving bag from conveyor belt %d to %d...\n", from_belt, to_belt);
    bag->conveyor_belt = to_belt;
}

// Sort bags by weight
void sort_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Main function
int main() {
    init_random_seed();

    // Create bags
    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = generate_random_weight();
        bags[i].conveyor_belt = rand() % NUM_CONVEYOR_BELTS;
    }

    // Print initial state of bags
    printf("Initial state of bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    // Sort bags by weight
    sort_bags(bags, NUM_BAGS);

    // Print sorted state of bags
    printf("Sorted state of bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}