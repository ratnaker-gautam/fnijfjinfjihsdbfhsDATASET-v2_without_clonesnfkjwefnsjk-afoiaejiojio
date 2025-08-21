//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_WEIGHT_LIMIT 50

// Struct to represent a bag
typedef struct {
    int weight;
    int destination;
} Bag;

// Function to generate random bag weights
void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

// Function to sort bags by destination
void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Function to print the bags and their destinations
void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d weighs %d kg and is destined for location %d\n", i + 1, bags[i].weight, bags[i].destination);
    }
}

// Function to load bags onto planes based on their destination
void loadPlanes(Bag bags[], int numPlanes) {
    int numBagsPerPlane = NUM_BAGS / numPlanes;
    int remainingBags = NUM_BAGS % numPlanes;

    for (int i = 0; i < numPlanes; i++) {
        int startIndex = i * numBagsPerPlane;
        int endIndex = (i == numPlanes - 1)? NUM_BAGS - 1 : (i + 1) * numBagsPerPlane - 1;

        for (int j = startIndex; j <= endIndex; j++) {
            bags[j].destination = i + 1;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    printBags(bags);

    int numPlanes = 5;
    loadPlanes(bags, numPlanes);

    return 0;
}