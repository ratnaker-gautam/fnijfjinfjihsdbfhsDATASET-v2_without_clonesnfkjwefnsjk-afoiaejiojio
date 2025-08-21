//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5

// Define the baggage structure
typedef struct {
    int id;
    int destination;
    int carousel;
    bool scanned;
} Baggage;

// Declare global variables
Baggage baggage[NUM_BAGS];
int numBags;
int numScanned;

// Function to generate random baggage ID
int generateBaggageID() {
    return rand() % 1000;
}

// Function to generate random baggage destination
int generateBaggageDestination() {
    return rand() % NUM_DESTINATIONS;
}

// Function to generate random baggage carousel
int generateBaggageCarousel() {
    return rand() % NUM_CAROUSELS;
}

// Function to initialize baggage
void initializeBaggage() {
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage[i].id = generateBaggageID();
        baggage[i].destination = generateBaggageDestination();
        baggage[i].carousel = generateBaggageCarousel();
        baggage[i].scanned = false;
    }
    numBags = NUM_BAGS;
    numScanned = 0;
}

// Function to print baggage status
void printBaggageStatus() {
    printf("\nBaggage Status:\n");
    printf("Total Bags: %d\n", numBags);
    printf("Scanned Bags: %d\n", numScanned);
    printf("Unscanned Bags: %d\n", numBags - numScanned);
}

// Function to simulate baggage handling
void simulateBaggageHandling() {
    srand(time(NULL));
    initializeBaggage();
    while (numScanned < numBags) {
        int bagIndex = rand() % numBags;
        if (!baggage[bagIndex].scanned) {
            baggage[bagIndex].scanned = true;
            numScanned++;
            printf("Baggage %d scanned and sent to carousel %d for destination %d\n", baggage[bagIndex].id, baggage[bagIndex].carousel, baggage[bagIndex].destination);
        }
    }
}

// Main function
int main() {
    printf("Welcome to the futuristic Airport Baggage Handling Simulation!\n");
    simulateBaggageHandling();
    printBaggageStatus();
    return 0;
}