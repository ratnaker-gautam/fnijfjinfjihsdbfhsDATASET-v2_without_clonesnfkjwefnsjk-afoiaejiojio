//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50

// Baggage structure
typedef struct {
    int id;
    int destination;
    int weight;
} Baggage;

// Baggage handling functions
void generateBags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].weight = rand() % 50 + 1;
    }
}

void sortBags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID %d, Destination %d, Weight %d\n", i + 1, bags[i].id, bags[i].destination, bags[i].weight);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Generate baggage
    Baggage bags[NUM_BAGS];
    generateBags(bags);

    // Print initial state
    printf("Initial State:\n");
    printBags(bags);

    // Sort baggage by destination
    sortBags(bags);

    // Print sorted state
    printf("\nSorted by Destination:\n");
    printBags(bags);

    return 0;
}