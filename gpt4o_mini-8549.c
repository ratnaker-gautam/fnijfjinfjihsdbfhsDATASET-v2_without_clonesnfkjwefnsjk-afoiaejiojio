//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_CARRIERS 3

typedef struct {
    int id;
    int weight; 
} Baggage;

typedef struct {
    int id;
    int current_capacity;
} Carrier;

Carrier carriers[MAX_CARRIERS];
Baggage bags[MAX_BAGS];

void initializeCarriers() {
    for (int i = 0; i < MAX_CARRIERS; i++) {
        carriers[i].id = i + 1;
        carriers[i].current_capacity = 0;
    }
}

void createBags() {
    srand(time(NULL));
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 50 + 1; // weight between 1 and 50
    }
}

void printCarrierStatus() {
    printf("\nCarrier Status:\n");
    for (int i = 0; i < MAX_CARRIERS; i++) {
        printf("Carrier %d: %d kg loaded\n", carriers[i].id, carriers[i].current_capacity);
    }
}

void printBaggage() {
    printf("\nCurrent Bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: %d kg\n", bags[i].id, bags[i].weight);
    }
}

void handleBaggage() {
    for (int i = 0; i < MAX_BAGS; i++) {
        int assigned = 0;
        while (!assigned) {
            int carrier_index = rand() % MAX_CARRIERS;
            if (carriers[carrier_index].current_capacity + bags[i].weight <= 100) {
                carriers[carrier_index].current_capacity += bags[i].weight;
                printf("Bag %d (weight %d kg) assigned to Carrier %d! 🚀\n", bags[i].id, bags[i].weight, carrier_index + 1);
                assigned = 1;
            } else {
                printf("Bag %d is too heavy for Carrier %d! Trying another carrier... 😅\n", bags[i].id, carrier_index + 1);
            }
            sleep(1);
        }
    }
}

int main() {
    printf("Welcome to the Wacky Airport Baggage Handling Simulation! 🎉\n\n");
  
    // Initialize carriers
    initializeCarriers();
  
    // Create baggage
    createBags();
  
    // Print initial information
    printBaggage();
    printCarrierStatus();
  
    // Handle the baggage
    handleBaggage();
  
    // Summarize final status
    printf("\nFinal Carrier Status:\n");
    for (int i = 0; i < MAX_CARRIERS; i++) {
        printf("Carrier %d: %d kg loaded\n", carriers[i].id, carriers[i].current_capacity);
    }
  
    printf("\nAll bags are on board, except those too heavy for the carriers! Have a pleasant flight! 🛫✈️\n");
    return 0;
}