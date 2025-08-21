//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WEIGHT 50

// Struct to represent a bag
typedef struct {
    int weight;
    char destination[20];
} Bag;

// Function to generate a random weight between 1 and 50
int generateWeight() {
    return rand() % MAX_WEIGHT + 1;
}

// Function to generate a random destination string
void generateDestination(char* dest) {
    const char* cities[] = {"Romeo", "Juliet", "Verona", "Milan", "Venice", "Florence", "Naples", "Turin", "Palermo", "Genoa"};
    int index = rand() % 10;
    strcpy(dest, cities[index]);
}

// Function to print the contents of a bag
void printBag(Bag bag) {
    printf("Weight: %d kg, Destination: %s\n", bag.weight, bag.destination);
}

// Function to sort bags by weight in ascending order
void sortBags(Bag bags[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bags[j].weight < bags[i].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Main function to simulate baggage handling
int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];

    // Generate random bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = generateWeight();
        generateDestination(bags[i].destination);
    }

    // Print unsorted bags
    printf("Unsorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    // Sort bags by weight
    sortBags(bags, NUM_BAGS);

    // Print sorted bags
    printf("\nSorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}