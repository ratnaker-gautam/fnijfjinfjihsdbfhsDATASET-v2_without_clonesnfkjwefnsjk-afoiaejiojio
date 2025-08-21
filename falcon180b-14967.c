//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10

// Structure for a bag
typedef struct {
    int flight_number;
    int destination;
} Bag;

// Function prototypes
void generate_bags(Bag bags[]);
void print_bag(Bag bag);
int get_random_number(int min, int max);

int main() {
    Bag bags[NUM_BAGS];

    // Generate bags
    generate_bags(bags);

    // Print bags
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}

// Generate bags with random flight numbers and destinations
void generate_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_number = get_random_number(1, NUM_FLIGHTS);
        bags[i].destination = get_random_number(1, NUM_FLIGHTS);
    }
}

// Print a bag
void print_bag(Bag bag) {
    printf("Flight number: %d\n", bag.flight_number);
    printf("Destination: %d\n", bag.destination);
}

// Get a random number between min and max
int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}