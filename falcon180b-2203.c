//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_WEIGHT_LIMIT 50
#define BAG_SIZE_LIMIT 100

// structure for a baggage item
typedef struct {
    int id;
    int weight;
    int size;
    int destination;
} Baggage;

// function to generate a random baggage item
Baggage generateBaggage() {
    Baggage bag;
    bag.id = rand() % NUM_BAGS;
    bag.weight = rand() % BAG_WEIGHT_LIMIT + 1;
    bag.size = rand() % BAG_SIZE_LIMIT + 1;
    bag.destination = rand() % NUM_DESTINATIONS;
    return bag;
}

// function to print a baggage item
void printBaggage(Baggage bag) {
    printf("ID: %d\n", bag.id);
    printf("Weight: %d kg\n", bag.weight);
    printf("Size: %d cm\n", bag.size);
    printf("Destination: %d\n", bag.destination);
}

// function to sort baggage items by destination
void sortBaggage(Baggage bags[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bags[i].destination > bags[j].destination) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// main function to simulate baggage handling
int main() {
    srand(time(NULL));

    // generate baggage items
    Baggage bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i] = generateBaggage();
    }

    // print unsorted baggage items
    printf("Unsorted baggage items:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBaggage(bags[i]);
    }

    // sort baggage items by destination
    sortBaggage(bags, NUM_BAGS);

    // print sorted baggage items
    printf("\nSorted baggage items:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBaggage(bags[i]);
    }

    return 0;
}