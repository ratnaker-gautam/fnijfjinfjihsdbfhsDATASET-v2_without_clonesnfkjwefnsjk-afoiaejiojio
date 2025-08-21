//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000 // number of bags to be handled

// bag structure
typedef struct {
    int id; // bag id
    int destination; // destination airport
    int status; // current status of the bag (0 = not handled, 1 = handled)
} Bag;

// functions
void initBags(Bag bags[]);
int generateRandomId();
int generateRandomDestination();
int handleBag(Bag bag);
void printBag(Bag bag);
void printBags(Bag bags[], int numBags);

// main function
int main() {
    srand(time(0)); // seed the random number generator with current time

    Bag bags[NUM_BAGS];
    initBags(bags); // initialize the bags with random ids and destinations

    int numHandledBags = 0;
    while (numHandledBags < NUM_BAGS) {
        int bagId = rand() % NUM_BAGS; // select a random bag
        Bag bag = bags[bagId];
        if (bag.status == 0) { // if the bag is not handled yet
            numHandledBags++;
            handleBag(bag); // handle the bag
        }
    }

    printf("Handled %d bags.\n", numHandledBags);
    return 0;
}

// initialize the bags with random ids and destinations
void initBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = generateRandomId();
        bags[i].destination = generateRandomDestination();
        bags[i].status = 0; // not handled yet
    }
}

// generate a random bag id (between 1 and 1000)
int generateRandomId() {
    return rand() % 1000 + 1;
}

// generate a random destination airport (between 1 and 10)
int generateRandomDestination() {
    return rand() % 10 + 1;
}

// handle a bag (change its status to handled)
int handleBag(Bag bag) {
    bag.status = 1; // mark the bag as handled
    printf("Handled bag %d going to %d.\n", bag.id, bag.destination);
    return 1;
}

// print a bag
void printBag(Bag bag) {
    printf("Bag %d going to %d (status: %d)\n", bag.id, bag.destination, bag.status);
}

// print all bags
void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }
}