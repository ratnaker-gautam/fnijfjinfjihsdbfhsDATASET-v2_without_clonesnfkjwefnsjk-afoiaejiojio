//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_DESTINATIONS 20
#define MAX_BAG_SIZE 50
#define MIN_BAG_SIZE 1

typedef struct {
    int flightNumber;
    int destination;
} Flight;

typedef struct {
    int size;
    int destination;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].size = rand() % MAX_BAG_SIZE + MIN_BAG_SIZE;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void generateFlights(Flight flights[], int numFlights) {
    for (int i = 0; i < numFlights; i++) {
        flights[i].flightNumber = i + 1;
        flights[i].destination = rand() % NUM_DESTINATIONS;
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Size %d, Destination %d\n", i + 1, bags[i].size, bags[i].destination);
    }
}

void printFlights(Flight flights[], int numFlights) {
    for (int i = 0; i < numFlights; i++) {
        printf("Flight %d: Destination %d\n", flights[i].flightNumber, flights[i].destination);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    Flight flights[NUM_FLIGHTS];

    generateBags(bags, NUM_BAGS);
    generateFlights(flights, NUM_FLIGHTS);

    printf("Bags:\n");
    printBags(bags, NUM_BAGS);

    printf("\nFlights:\n");
    printFlights(flights, NUM_FLIGHTS);

    return 0;
}