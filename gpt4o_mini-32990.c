//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 10
#define MAX_FLIGHTS 5

// Define a structure for baggage
typedef struct {
    int bagID;
    char ownerName[50];
    double weight; // in kg
} Baggage;

// Define a structure for a flight
typedef struct {
    int flightID;
    Baggage bags[MAX_BAGS];
    int bagCount;
} Flight;

// Function prototypes
void loadBaggage(Flight *flight);
void unloadBaggage(Flight *flight);
void displayBaggage(Flight *flight);
void simulateBaggageHandling();

int main() {
    srand(time(NULL)); // Seed for random number generation
    simulateBaggageHandling();
    return 0;
}

// Function to simulate the baggage handling system
void simulateBaggageHandling() {
    Flight flights[MAX_FLIGHTS];
    int flightCount = 0;

    // Generate flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flightID = i + 1;
        flights[i].bagCount = 0;
    }

    // Load baggage for each flight
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Loading baggage for Flight ID: %d\n", flights[i].flightID);
        loadBaggage(&flights[i]);
        flightCount++;
        printf("\n");
    }

    // Unload baggage for each flight
    for (int i = 0; i < flightCount; i++) {
        printf("Unloading baggage for Flight ID: %d\n", flights[i].flightID);
        unloadBaggage(&flights[i]);
        printf("\n");
    }
}

// Function to load baggage onto a flight
void loadBaggage(Flight *flight) {
    int bagsToLoad = rand() % (MAX_BAGS + 1);
    for (int i = 0; i < bagsToLoad; i++) {
        if (flight->bagCount < MAX_BAGS) {
            flight->bags[flight->bagCount].bagID = flight->bagCount + 1;
            sprintf(flight->bags[flight->bagCount].ownerName, "Owner %d", flight->bagCount + 1);
            flight->bags[flight->bagCount].weight = (rand() % 30) + 5; // Random weight between 5 and 35 kg
            flight->bagCount++;
            printf("Loaded Bag ID: %d, Owner: %s, Weight: %.2f kg\n",
                   flight->bags[flight->bagCount - 1].bagID,
                   flight->bags[flight->bagCount - 1].ownerName,
                   flight->bags[flight->bagCount - 1].weight);
        }
    }
}

// Function to unload baggage from a flight
void unloadBaggage(Flight *flight) {
    if (flight->bagCount == 0) {
        printf("No baggage to unload for Flight ID: %d\n", flight->flightID);
        return;
    }

    for (int i = 0; i < flight->bagCount; i++) {
        printf("Unloading Bag ID: %d, Owner: %s, Weight: %.2f kg\n",
               flight->bags[i].bagID,
               flight->bags[i].ownerName,
               flight->bags[i].weight);
    }

    // Reset bag count after unloading
    flight->bagCount = 0;
}