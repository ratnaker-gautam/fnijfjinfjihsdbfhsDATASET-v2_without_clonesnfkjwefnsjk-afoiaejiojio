//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100 // Number of bags to simulate

// Struct to represent a baggage
typedef struct {
    int id; // Baggage ID
    int destination; // Destination airport code
} Baggage;

// Function to generate a random destination airport code
int generateDestination() {
    int code = rand() % 1000; // Generate a 3-digit code
    while (code < 100) { // Ensure it's not a reserved code
        code = rand() % 1000;
    }
    return code;
}

// Function to print a baggage
void printBaggage(Baggage baggage) {
    printf("Baggage %d is destined for airport %d.\n", baggage.id, baggage.destination);
}

// Function to simulate the movement of a baggage through the system
void simulateBaggageMovement(Baggage baggage, int numHubs) {
    int currentHub = 0; // Start at the origin airport
    time_t startTime = time(NULL); // Record the start time

    // Move the baggage through each hub
    for (int i = 0; i < numHubs; i++) {
        currentHub++; // Move to the next hub

        // Print the current location and time
        printf("Baggage %d has arrived at hub %d at %s.\n", baggage.id, currentHub, ctime(&startTime));

        // Wait for a random amount of time at this hub
        int waitTime = rand() % 10; // Wait between 0 and 9 seconds
        printf("Baggage %d is waiting at hub %d for %d seconds...\n", baggage.id, currentHub, waitTime);
        sleep(waitTime); // Pause the program for the specified amount of time
    }

    // Print the final destination and time
    printf("Baggage %d has reached its final destination, airport %d, at %s.\n", baggage.id, baggage.destination, ctime(&startTime));
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Create an array of baggage
    Baggage baggage[NUM_BAGS];

    // Populate the baggage array with random IDs and destinations
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage[i].id = i + 1; // Baggage ID starts at 1
        baggage[i].destination = generateDestination(); // Generate a random destination airport code
    }

    // Simulate the movement of each baggage through the system
    for (int i = 0; i < NUM_BAGS; i++) {
        simulateBaggageMovement(baggage[i], 3); // Move through 3 hubs
    }

    return 0;
}