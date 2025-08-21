//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_SIZE 50
#define MAX_BAG_WEIGHT 50

// Define the structure of a bag
typedef struct {
    char name[30];
    int size;
    int weight;
} Bag;

// Function prototypes
void generateBags(Bag bags[]);
void displayBag(Bag bag);
int getRandomWeight();
int getRandomSize();

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    generateBags(bags);
    return 0;
}

// Function to generate random bags
void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        strcpy(bags[i].name, "Bag ");
        int randomSize = getRandomSize();
        int randomWeight = getRandomWeight();
        bags[i].size = randomSize;
        bags[i].weight = randomWeight;
        printf("Generated bag %d with size %d and weight %d\n", i+1, randomSize, randomWeight);
    }
}

// Function to display a bag's details
void displayBag(Bag bag) {
    printf("Name: %s\nSize: %d\nWeight: %d\n", bag.name, bag.size, bag.weight);
}

// Function to get a random weight between 1 and MAX_BAG_WEIGHT
int getRandomWeight() {
    return rand() % MAX_BAG_WEIGHT + 1;
}

// Function to get a random size between 1 and MAX_BAG_SIZE
int getRandomSize() {
    return rand() % MAX_BAG_SIZE + 1;
}