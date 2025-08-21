//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_DESTINATIONS 5

typedef struct {
    int flight_number;
    char origin;
    char destination;
} Flight;

typedef struct {
    int flight_number;
    int destination;
    char status;
} Bag;

Flight flights[NUM_FLIGHTS];
Bag bags[NUM_BAGS];

void generateFlights() {
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].origin = 'A' + (i % 5);
        flights[i].destination = 'A' + ((i + 1) % 5);
    }
}

void generateBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int flight_number = rand() % NUM_FLIGHTS;
        bags[i].flight_number = flight_number + 1;
        bags[i].destination = flights[flight_number].destination;
        bags[i].status = 'U';
    }
}

void printFlight(Flight flight) {
    printf("Flight %d: %c -> %c\n", flight.flight_number, flight.origin, flight.destination);
}

void printBag(Bag bag) {
    printf("Bag %d: Flight %d, Destination %c, Status %c\n", bag.flight_number, bag.flight_number, bag.destination, bag.status);
}

void sortBagsByFlight() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].flight_number > bags[j].flight_number) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printSortedBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
}

int main() {
    srand(time(NULL));
    generateFlights();
    generateBags();
    sortBagsByFlight();
    printSortedBags();
    return 0;
}