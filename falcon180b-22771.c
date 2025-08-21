//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled
#define MAX_BAGS 100

// Define the data structure for a bag
typedef struct {
    int id;
    char destination[20];
    int priority;
} Bag;

// Function to generate a random bag ID
int generateBagID() {
    return rand() % MAX_BAGS;
}

// Function to generate a random destination
void generateDestination(char* destination) {
    strcpy(destination, "City_");
    int i = rand() % 10 + 1;
    sprintf(&destination[5], "%d", i);
}

// Function to generate a random priority
int generatePriority() {
    return rand() % 3;
}

// Function to print a bag
void printBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Priority: %d\n", bag.priority);
}

// Function to sort bags by priority
void sortBags(Bag bags[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bags[j].priority > bags[i].priority) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Function to simulate the baggage handling process
void simulate(Bag bags[], int n) {
    printf("Baggage handling process started...\n");
    sortBags(bags, n);
    for (int i = 0; i < n; i++) {
        printf("Handling bag %d with priority %d...\n", bags[i].id, bags[i].priority);
    }
    printf("Baggage handling process completed.\n");
}

// Main function
int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];

    // Generate random bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = generateBagID();
        generateDestination(bags[i].destination);
        bags[i].priority = generatePriority();
    }

    // Print the initial state of the bags
    printf("Initial state of bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printBag(bags[i]);
    }

    // Simulate the baggage handling process
    simulate(bags, MAX_BAGS);

    return 0;
}