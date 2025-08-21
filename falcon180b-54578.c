//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5

typedef struct {
    int id;
    int destination;
    int bagType;
} Bag;

typedef struct {
    int id;
    int numBags;
    Bag bags[MAX_BAGS];
} Flight;

Flight flights[MAX_FLIGHTS];
int numFlights;

void initFlights() {
    numFlights = 0;
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i;
        flights[i].numBags = 0;
    }
}

void addBag(int flightId, int bagId, int destination, int bagType) {
    flights[flightId].bags[flights[flightId].numBags++] = (Bag) {
       .id = bagId,
       .destination = destination,
       .bagType = bagType
    };
}

void printBags(Bag bag) {
    printf("Bag %d: Destination %d, Bag Type %d\n", bag.id, bag.destination, bag.bagType);
}

void printFlight(Flight flight) {
    printf("Flight %d:\n", flight.id);
    for (int i = 0; i < flight.numBags; i++) {
        printBags(flight.bags[i]);
    }
}

void printFlights() {
    printf("Flights:\n");
    for (int i = 0; i < numFlights; i++) {
        printFlight(flights[i]);
    }
}

void shuffleBags(Flight flight) {
    for (int i = 0; i < flight.numBags; i++) {
        int j = rand() % flight.numBags;
        Bag temp = flight.bags[i];
        flight.bags[i] = flight.bags[j];
        flight.bags[j] = temp;
    }
}

int main() {
    srand(time(0));
    initFlights();

    addBag(0, 1, 2, 1);
    addBag(0, 2, 3, 2);
    addBag(0, 3, 4, 3);
    addBag(1, 4, 5, 4);
    addBag(1, 5, 6, 5);

    printFlights();

    shuffleBags(flights[0]);
    shuffleBags(flights[1]);

    printFlights();

    return 0;
}