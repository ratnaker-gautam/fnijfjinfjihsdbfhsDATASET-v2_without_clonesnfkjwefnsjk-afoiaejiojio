//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 10
#define MAX_FLIGHTS 5

typedef struct {
    int id;
    char flightNumber[10];
    char destination[20];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int bagCount;
} Flight;

void initializeFlight(Flight *flight, const char *flightNumber, const char *destination) {
    flight->bagCount = 0;
    strncpy(flight->bags[flight->bagCount].flightNumber, flightNumber, 9);
    strncpy(flight->bags[flight->bagCount].destination, destination, 19);
    flight->bags[flight->bagCount].id = flight->bagCount + 1; // Starting ID from 1
    flight->bagCount++;
}

void addBag(Flight *flight, int id, const char* flightNumber, const char* destination) {
    if (flight->bagCount < MAX_BAGS) {
        flight->bags[flight->bagCount].id = id;
        strncpy(flight->bags[flight->bagCount].flightNumber, flightNumber, 9);
        strncpy(flight->bags[flight->bagCount].destination, destination, 19);
        flight->bagCount++;
        printf("🎒 Bag added: ID %d, Flight %s, Destination %s 🎉\n", id, flightNumber, destination);
    } else {
        printf("🌧️ Sorry! No more bags can be added to flight %s 📦\n", flightNumber);
    }
}

void displayBags(Flight *flight) {
    printf("📦 Baggage List for Flight %s:\n", flight->bags[0].flightNumber);
    for (int i = 0; i < flight->bagCount; i++) {
        printf(" - Bag ID: %d, Destination: %s\n", flight->bags[i].id, flight->bags[i].destination);
    }
    printf("😊 Total bags: %d\n", flight->bagCount);
}

void processBags(Flight *flight) {
    printf("🛳️ Processing bags for Flight %s...\n", flight->bags[0].flightNumber);
    for (int i = 0; i < flight->bagCount; i++) {
        printf("📦 Bag ID: %d with destination: %s has been processed! ✅\n",
               flight->bags[i].id, flight->bags[i].destination);
    }
    printf("🎉 All bags processed successfully!\n");
}

int main() {
    srand(time(NULL));
    Flight flights[MAX_FLIGHTS];
    int flightCount = 0;

    // Initializing flights
    initializeFlight(&flights[flightCount++], "AA123", "New York");
    initializeFlight(&flights[flightCount++], "BB456", "Los Angeles");
    initializeFlight(&flights[flightCount++], "CC789", "Chicago");
    
    // Adding bags
    addBag(&flights[0], 1, flights[0].bags[0].flightNumber, flights[0].bags[0].destination);
    addBag(&flights[0], 2, flights[0].bags[0].flightNumber, "Miami");
    addBag(&flights[1], 3, flights[1].bags[0].flightNumber, "Seattle");
    addBag(&flights[2], 4, flights[2].bags[0].flightNumber, "Denver");
    
    // Displaying bags
    for (int i = 0; i < flightCount; i++) {
        displayBags(&flights[i]);
    }
    
    // Processing bags
    for (int i = 0; i < flightCount; i++) {
        processBags(&flights[i]);
    }

    // Final message
    printf("😊 All flights have been successfully checked in! Have a nice journey! ✈️\n");

    return 0;
}