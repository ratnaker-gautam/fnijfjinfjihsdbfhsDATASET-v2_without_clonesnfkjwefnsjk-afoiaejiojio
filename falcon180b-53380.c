//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define MAX_BAGS_PER_DESTINATION 20
#define MAX_BAGS_PER_FLIGHT 50
#define MAX_FLIGHTS_PER_DAY 10

typedef struct {
    int destination;
    int numBags;
} Flight;

Flight flights[MAX_FLIGHTS_PER_DAY];
int numFlights;

void generateFlights() {
    srand(time(NULL));
    for (int i = 0; i < MAX_FLIGHTS_PER_DAY; i++) {
        flights[i].destination = rand() % NUM_DESTINATIONS;
        flights[i].numBags = rand() % MAX_BAGS_PER_FLIGHT + 1;
        numFlights++;
    }
}

void displayFlights() {
    printf("Flights for the day:\n");
    for (int i = 0; i < numFlights; i++) {
        printf("Flight %d: Destination %d, %d bags\n", i+1, flights[i].destination, flights[i].numBags);
    }
}

void distributeBags(int bags[]) {
    int bagsPerDestination[NUM_DESTINATIONS] = {0};
    for (int i = 0; i < NUM_BAGS; i++) {
        int destination = rand() % NUM_DESTINATIONS;
        bags[i] = destination;
        bagsPerDestination[destination]++;
    }
}

int main() {
    int bags[NUM_BAGS];
    distributeBags(bags);

    int numBagsPerDestination[NUM_DESTINATIONS] = {0};
    for (int i = 0; i < NUM_BAGS; i++) {
        numBagsPerDestination[bags[i]]++;
    }

    displayFlights();

    return 0;
}