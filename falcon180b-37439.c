//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_PASSENGERS 500
#define MAX_BAGGAGES 5

typedef struct {
    int flight_number;
    int num_passengers;
    int num_bags;
} Flight;

typedef struct {
    int passenger_id;
    int num_bags;
} Passenger;

typedef struct {
    int bag_id;
    int flight_number;
    int destination;
} Baggage;

Flight flights[MAX_FLIGHTS];
Passenger passengers[MAX_PASSENGERS];
Baggage baggages[MAX_BAGGAGES];

int main() {
    srand(time(NULL));

    // Initialize flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].num_passengers = rand() % MAX_PASSENGERS + 1;
        flights[i].num_bags = rand() % MAX_BAGGAGES + 1;
    }

    // Initialize passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].passenger_id = i + 1;
        passengers[i].num_bags = rand() % MAX_BAGGAGES + 1;
    }

    // Initialize baggages
    for (int i = 0; i < MAX_BAGGAGES; i++) {
        baggages[i].bag_id = i + 1;
        baggages[i].flight_number = rand() % MAX_FLIGHTS + 1;
        baggages[i].destination = rand() % 2? "New York" : "Los Angeles";
    }

    // Print flight details
    printf("Flight Details:\n");
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d has %d passengers and %d bags.\n", flights[i].flight_number, flights[i].num_passengers, flights[i].num_bags);
    }

    // Print passenger details
    printf("\nPassenger Details:\n");
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d has %d bags.\n", passengers[i].passenger_id, passengers[i].num_bags);
    }

    // Print baggage details
    printf("\nBaggage Details:\n");
    for (int i = 0; i < MAX_BAGGAGES; i++) {
        printf("Baggage %d is on flight %d going to %s.\n", baggages[i].bag_id, baggages[i].flight_number, baggages[i].destination);
    }

    return 0;
}