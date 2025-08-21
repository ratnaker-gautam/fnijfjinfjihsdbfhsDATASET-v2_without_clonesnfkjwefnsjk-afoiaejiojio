//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_DESTINATIONS 100

typedef struct {
    int flight_number;
    char origin[20];
    char destination[20];
} Flight;

typedef struct {
    int flight_number;
    int destination_index;
} Baggage;

Flight flights[MAX_FLIGHTS];
Baggage baggage[MAX_BAGS];
char destinations[MAX_DESTINATIONS][20];

void generateFlights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].origin, "City %d", i + 1);
        sprintf(flights[i].destination, "City %d", rand() % MAX_DESTINATIONS + 1);
    }
}

void generateBaggage() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        baggage[i].flight_number = rand() % MAX_FLIGHTS + 1;
        baggage[i].destination_index = rand() % MAX_DESTINATIONS;
    }
}

void printFlight(Flight flight) {
    printf("Flight %d: %s -> %s\n", flight.flight_number, flight.origin, flight.destination);
}

void printBaggage(Baggage baggage) {
    printf("Baggage for Flight %d going to %s\n", baggage.flight_number, destinations[baggage.destination_index]);
}

int main() {
    srand(time(NULL));

    generateFlights();
    generateBaggage();

    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printBaggage(baggage[i]);
    }

    return 0;
}