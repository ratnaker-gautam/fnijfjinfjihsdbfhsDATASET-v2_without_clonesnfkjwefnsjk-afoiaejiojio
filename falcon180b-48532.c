//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10
#define CAROUSEL_SIZE 25
#define BAG_WEIGHT_LIMIT 50

// Baggage structure
typedef struct {
    int weight;
    int destination;
    int carousel;
} Baggage;

// Carousel structure
typedef struct {
    int capacity;
    int num_bags;
    Baggage bags[CAROUSEL_SIZE];
} Carousel;

// Function to generate random baggage weight
int generate_bag_weight() {
    return rand() % BAG_WEIGHT_LIMIT + 1;
}

// Function to generate random baggage destination
int generate_bag_destination() {
    return rand() % 10;
}

// Function to generate random baggage carousel
int generate_bag_carousel() {
    return rand() % NUM_CAROUSELS;
}

// Function to print baggage information
void print_baggage(Baggage bag) {
    printf("Weight: %d kg\n", bag.weight);
    printf("Destination: %d\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
}

// Function to print carousel information
void print_carousel(Carousel carousel) {
    printf("Capacity: %d bags\n", carousel.capacity);
    printf("Number of bags: %d\n", carousel.num_bags);
    for (int i = 0; i < carousel.num_bags; i++) {
        print_baggage(carousel.bags[i]);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize carousels
    Carousel carousels[NUM_CAROUSELS];
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i].capacity = CAROUSEL_SIZE;
        carousels[i].num_bags = 0;
    }

    // Generate and distribute baggage
    for (int i = 0; i < NUM_BAGS; i++) {
        Baggage bag = { generate_bag_weight(), generate_bag_destination(), generate_bag_carousel() };
        carousels[bag.carousel].bags[carousels[bag.carousel].num_bags++] = bag;
    }

    // Print carousel information
    printf("Baggage handling simulation\n");
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        print_carousel(carousels[i]);
    }

    return 0;
}