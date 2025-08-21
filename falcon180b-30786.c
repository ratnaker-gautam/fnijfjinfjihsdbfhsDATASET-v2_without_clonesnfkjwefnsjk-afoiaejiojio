//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_WEIGHT_LIMIT 50

// Baggage structure
typedef struct {
    int weight;
    int destination_carousel;
} Baggage;

// Carousel structure
typedef struct {
    int carousel_number;
    int num_bags;
    Baggage bags[NUM_BAGS];
} Carousel;

// Function prototypes
void generate_bags(Baggage bags[], int num_bags);
void distribute_bags(Carousel carousels[], int num_carousels, Baggage bags[], int num_bags);
void print_carousel(Carousel carousel);

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Generate bags
    Baggage bags[NUM_BAGS];
    generate_bags(bags, NUM_BAGS);

    // Distribute bags to carousels
    Carousel carousels[NUM_CAROUSELS];
    distribute_bags(carousels, NUM_CAROUSELS, bags, NUM_BAGS);

    // Print the contents of each carousel
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        print_carousel(carousels[i]);
    }

    return 0;
}

// Generate bags with random weights and destinations
void generate_bags(Baggage bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1; // Random weight between 1 and 50
        bags[i].destination_carousel = rand() % NUM_CAROUSELS; // Random destination carousel
    }
}

// Distribute bags to carousels based on their destination
void distribute_bags(Carousel carousels[], int num_carousels, Baggage bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        int carousel_number = bags[i].destination_carousel;
        carousels[carousel_number].bags[carousels[carousel_number].num_bags++] = bags[i];
    }
}

// Print the contents of a carousel
void print_carousel(Carousel carousel) {
    printf("Carousel %d:\n", carousel.carousel_number);
    for (int i = 0; i < carousel.num_bags; i++) {
        printf("Bag %d weighs %d kg and is destined for carousel %d\n", i+1, carousel.bags[i].weight, carousel.bags[i].destination_carousel);
    }
}