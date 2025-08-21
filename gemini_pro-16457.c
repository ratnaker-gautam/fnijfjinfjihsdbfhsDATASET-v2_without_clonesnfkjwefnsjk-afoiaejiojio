//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled at a time
#define MAX_BAGS 10

// Define the maximum number of minutes that a bag can take to be handled
#define MAX_HANDLING_TIME 60

// Define the probability of a bag being lost
#define PROBABILITY_OF_LOSS 0.05

// Create a struct to represent a bag
typedef struct bag {
    int id;
    int weight;
    int handling_time;
    int lost;
} bag;

// Create a function to generate a random bag
bag generate_bag() {
    bag b;
    b.id = rand() % 1000;
    b.weight = rand() % 50;
    b.handling_time = rand() % MAX_HANDLING_TIME;
    b.lost = (rand() % 100) < (PROBABILITY_OF_LOSS * 100);
    return b;
}

// Create a function to simulate the handling of a bag
void handle_bag(bag *b) {
    // Sleep for the handling time
    sleep(b->handling_time);

    // Check if the bag was lost
    if (b->lost) {
        printf("Bag %d was lost.\n", b->id);
    } else {
        printf("Bag %d was handled successfully.\n", b->id);
    }
}

// Create a function to simulate the handling of multiple bags
void handle_bags(bag *bags, int num_bags) {
    // Create a thread for each bag
    pthread_t threads[num_bags];
    for (int i = 0; i < num_bags; i++) {
        pthread_create(&threads[i], NULL, (void *)handle_bag, &bags[i]);
    }

    // Join the threads
    for (int i = 0; i < num_bags; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Create a function to main
int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate a random number of bags
    int num_bags = rand() % MAX_BAGS;

    // Create an array of bags
    bag bags[num_bags];

    // Generate the bags
    for (int i = 0; i < num_bags; i++) {
        bags[i] = generate_bag();
    }

    // Handle the bags
    handle_bags(bags, num_bags);

    return 0;
}