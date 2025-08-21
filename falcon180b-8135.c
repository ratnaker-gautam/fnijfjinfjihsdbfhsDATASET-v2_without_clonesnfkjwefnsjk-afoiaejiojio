//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

// Struct to represent a baggage carousel
typedef struct {
    int numBags;
    int bags[BAG_SIZE];
} Carousel;

// Function to initialize a carousel with random bags
void initCarousel(Carousel *c) {
    for (int i = 0; i < BAG_SIZE; i++) {
        c->bags[i] = rand() % NUM_BAGS;
    }
    c->numBags = BAG_SIZE;
}

// Function to print the contents of a carousel
void printCarousel(Carousel c) {
    for (int i = 0; i < BAG_SIZE; i++) {
        printf("%d ", c.bags[i]);
    }
    printf("\n");
}

// Function to simulate baggage handling
void baggageHandling() {
    srand(time(NULL));

    // Initialize carousels with random bags
    Carousel carousels[NUM_CAROUSELS];
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        initCarousel(&carousels[i]);
    }

    // Simulate baggage handling for 10 rounds
    for (int round = 0; round < 10; round++) {
        // Print current state of carousels
        printf("Round %d:\n", round);
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            printCarousel(carousels[i]);
        }

        // Move bags between carousels
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            for (int j = 0; j < BAG_SIZE; j++) {
                int bag = carousels[i].bags[j];
                int destCarousel = rand() % NUM_CAROUSELS;
                int destPos = rand() % BAG_SIZE;

                // Remove bag from source carousel
                carousels[i].bags[j] = carousels[i].bags[BAG_SIZE - 1];
                carousels[i].numBags--;

                // Add bag to destination carousel
                carousels[destCarousel].bags[destPos] = bag;
                carousels[destCarousel].numBags++;
            }
        }
    }
}

int main() {
    baggageHandling();
    return 0;
}