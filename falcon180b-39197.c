//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled
#define MAX_BAGS 100

// Define the maximum weight limit for a bag
#define MAX_WEIGHT 50

// Define the structure for a bag
typedef struct {
    int weight;
    int destination;
} Bag;

// Function to generate a random weight for a bag
int generateWeight() {
    return rand() % MAX_WEIGHT + 1;
}

// Function to generate a random destination for a bag
int generateDestination() {
    return rand() % 10 + 1;
}

// Function to sort bags by weight
void sortBags(Bag bags[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Function to simulate baggage handling
void baggageHandling(Bag bags[], int n) {
    // Sort bags by weight
    sortBags(bags, n);

    // Print sorted bags
    printf("Sorted bags by weight:\n");
    for (int i = 0; i < n; i++) {
        printf("Bag %d: Weight = %d, Destination = %d\n", i + 1, bags[i].weight, bags[i].destination);
    }

    // Check if any bags are overweight
    int overweightCount = 0;
    for (int i = 0; i < n; i++) {
        if (bags[i].weight > MAX_WEIGHT) {
            printf("Bag %d is overweight (Weight = %d).\n", i + 1, bags[i].weight);
            overweightCount++;
        }
    }
    if (overweightCount > 0) {
        printf("%d bags are overweight.\n", overweightCount);
    } else {
        printf("All bags are within the weight limit.\n");
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize bags
    Bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].weight = generateWeight();
        bags[i].destination = generateDestination();
    }

    // Simulate baggage handling
    baggageHandling(bags, MAX_BAGS);

    return 0;
}