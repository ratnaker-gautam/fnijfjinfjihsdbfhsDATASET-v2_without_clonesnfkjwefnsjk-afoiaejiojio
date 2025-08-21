//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 10
#define MIN_WEIGHT 5
#define MAX_WEIGHT 30
#define MAX_DESTINATIONS 5
#define NUM_STATIONS 3

typedef struct {
    int id;
    int weight; // in kg
    char destination[20];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int count;
} BagCollection;

// Function prototypes
void generateBags(BagCollection *collection);
void printBags(const BagCollection *collection);
void sortBags(BagCollection *collection);
void processBags(BagCollection *collection);

int main() {
    BagCollection collection;
    collection.count = 0;

    srand(time(NULL)); // Seed for randomness

    printf("=== Welcome to the Baggage Handling Simulation ===\n");
    generateBags(&collection);
    printBags(&collection);
    sortBags(&collection);
    processBags(&collection);
    
    printf("=== Simulation Complete ===\n");
    return 0;
}

void generateBags(BagCollection *collection) {
    char *destinations[MAX_DESTINATIONS] = {"New York", "Los Angeles", "Chicago", "Houston", "Miami"};
    
    for (int i = 0; i < MAX_BAGS; i++) {
        collection->bags[i].id = i + 1;
        collection->bags[i].weight = rand() % (MAX_WEIGHT - MIN_WEIGHT + 1) + MIN_WEIGHT;
        strcpy(collection->bags[i].destination, destinations[rand() % MAX_DESTINATIONS]);
        collection->count++;
    }
}

void printBags(const BagCollection *collection) {
    printf("=== Bag Information ===\n");
    for (int i = 0; i < collection->count; i++) {
        printf("Bag ID: %d, Weight: %dkg, Destination: %s\n",
               collection->bags[i].id,
               collection->bags[i].weight,
               collection->bags[i].destination);
    }
    printf("=======================\n");
}

void sortBags(BagCollection *collection) {
    // Simple bubble sort by weight (ascending)
    for (int i = 0; i < collection->count - 1; i++) {
        for (int j = 0; j < collection->count - i - 1; j++) {
            if (collection->bags[j].weight > collection->bags[j + 1].weight) {
                // Swap bags
                Bag temp = collection->bags[j];
                collection->bags[j] = collection->bags[j + 1];
                collection->bags[j + 1] = temp;
            }
        }
    }
    printf("Bags have been sorted by weight.\n");
}

void processBags(BagCollection *collection) {
    printf("=== Processing Bags ===\n");
    
    for (int station = 1; station <= NUM_STATIONS; station++) {
        printf("\nProcessing at Station %d:\n", station);
        for (int i = 0; i < collection->count; i++) {
            printf("Loading Bag ID: %d, Weight: %dkg, Destination: %s\n",
                   collection->bags[i].id,
                   collection->bags[i].weight,
                   collection->bags[i].destination);
        }
        printf("All bags processed at Station %d!\n", station);
    }
}