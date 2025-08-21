//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags and the number of belts
#define NUM_BAGS 100
#define NUM_BELTS 5

// Define the maximum weight of a bag
#define MAX_WEIGHT 100

// Define the maximum time a bag can spend on a belt
#define MAX_TIME 10

// Create a struct to represent a bag
typedef struct bag {
    int id;
    int weight;
    int time;
    int belt;
} bag_t;

// Create a struct to represent a belt
typedef struct belt {
    int id;
    int num_bags;
    bag_t *bags[NUM_BAGS];
} belt_t;

// Create an array of bags
bag_t bags[NUM_BAGS];

// Create an array of belts
belt_t belts[NUM_BELTS];

// Initialize the bags and belts
void init() {
    // Initialize the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % MAX_WEIGHT;
        bags[i].time = 0;
        bags[i].belt = -1;
    }

    // Initialize the belts
    for (int i = 0; i < NUM_BELTS; i++) {
        belts[i].id = i;
        belts[i].num_bags = 0;
        for (int j = 0; j < NUM_BAGS; j++) {
            belts[i].bags[j] = NULL;
        }
    }
}

// Load the bags onto the belts
void load_bags() {
    // Iterate over the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        // Find a random belt
        int belt = rand() % NUM_BELTS;

        // Add the bag to the belt
        belts[belt].bags[belts[belt].num_bags++] = &bags[i];

        // Update the bag's belt
        bags[i].belt = belt;
    }
}

// Move the bags along the belts
void move_bags() {
    // Iterate over the belts
    for (int i = 0; i < NUM_BELTS; i++) {
        // Iterate over the bags on the belt
        for (int j = 0; j < belts[i].num_bags; j++) {
            // Increment the bag's time
            belts[i].bags[j]->time++;

            // If the bag has been on the belt for too long, remove it
            if (belts[i].bags[j]->time > MAX_TIME) {
                belts[i].bags[j] = NULL;
                belts[i].num_bags--;
            }
        }
    }
}

// Unload the bags from the belts
void unload_bags() {
    // Iterate over the belts
    for (int i = 0; i < NUM_BELTS; i++) {
        // Iterate over the bags on the belt
        for (int j = 0; j < belts[i].num_bags; j++) {
            // Remove the bag from the belt
            belts[i].bags[j] = NULL;

            // Update the bag's belt
            bags[i].belt = -1;
        }

        // Reset the belt's number of bags
        belts[i].num_bags = 0;
    }
}

// Print the status of the bags
void print_status() {
    // Iterate over the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: weight = %d, time = %d, belt = %d\n",
            bags[i].id, bags[i].weight, bags[i].time, bags[i].belt);
    }
}

// Main function
int main() {
    // Initialize the bags and belts
    init();

    // Load the bags onto the belts
    load_bags();

    // Move the bags along the belts
    move_bags();

    // Unload the bags from the belts
    unload_bags();

    // Print the status of the bags
    print_status();

    return 0;
}