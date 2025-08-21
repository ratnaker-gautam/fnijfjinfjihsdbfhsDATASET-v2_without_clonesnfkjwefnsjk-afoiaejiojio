//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_DESTINATIONS 20
#define MAX_BAGS_PER_FLIGHT 50
#define MAX_BAGS_PER_DESTINATION 100
#define MAX_BAGS_PER_CONVEYOR 10

typedef struct {
    int flight_number;
    char origin[20];
    char destination[20];
} Flight;

typedef struct {
    int baggage_id;
    int flight_number;
    char destination[20];
} Baggage;

Flight flights[NUM_FLIGHTS];
Baggage baggages[NUM_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].origin, "City %d", rand() % NUM_DESTINATIONS + 1);
        sprintf(flights[i].destination, "City %d", rand() % NUM_DESTINATIONS + 1);
    }
}

void generate_baggage() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        baggages[i].baggage_id = i + 1;
        baggages[i].flight_number = rand() % NUM_FLIGHTS + 1;
        sprintf(baggages[i].destination, "City %d", rand() % NUM_DESTINATIONS + 1);
    }
}

void print_flight(Flight flight) {
    printf("Flight %d from %s to %s\n", flight.flight_number, flight.origin, flight.destination);
}

void print_baggage(Baggage baggage) {
    printf("Baggage %d for flight %d to %s\n", baggage.baggage_id, baggage.flight_number, baggage.destination);
}

int main() {
    srand(time(NULL));
    generate_flights();
    generate_baggage();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int flight_number = baggages[i].flight_number;
        int baggage_id = baggages[i].baggage_id;
        char destination[20];
        strcpy(destination, baggages[i].destination);

        Flight *flight = &flights[flight_number - 1];
        printf("Baggage %d is loaded onto flight %d from %s to %s\n", baggage_id, flight_number, flight->origin, destination);
    }

    return 0;
}