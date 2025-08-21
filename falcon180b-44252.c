//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50
#define CAROUSEL_SIZE 20

// Struct to represent a bag
typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

// Struct to represent a carousel
typedef struct {
    int id;
    int num_bags;
    Bag bags[CAROUSEL_SIZE];
} Carousel;

// Function prototypes
void generate_bags(Bag bags[], int num_bags);
void distribute_bags(Bag bags[], Carousel carousels[], int num_carousels);
void print_carousel(Carousel carousel);

int main() {
    srand(time(NULL)); // Seed the random number generator with current time

    // Generate bags
    Bag bags[NUM_BAGS];
    generate_bags(bags, NUM_BAGS);

    // Distribute bags to carousels
    Carousel carousels[NUM_CAROUSELS];
    distribute_bags(bags, carousels, NUM_CAROUSELS);

    // Print contents of each carousel
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d:\n", i + 1);
        print_carousel(carousels[i]);
    }

    return 0;
}

void generate_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].id = i + 1;
        strcpy(bags[i].destination, "Random Destination");
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void distribute_bags(Bag bags[], Carousel carousels[], int num_carousels) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel_id = bags[i].carousel;
        carousels[carousel_id - 1].bags[carousels[carousel_id - 1].num_bags++] = bags[i];
    }
}

void print_carousel(Carousel carousel) {
    printf("Number of bags: %d\n", carousel.num_bags);
    for (int i = 0; i < carousel.num_bags; i++) {
        printf("Bag ID: %d, Destination: %s\n", carousel.bags[i].id, carousel.bags[i].destination);
    }
}