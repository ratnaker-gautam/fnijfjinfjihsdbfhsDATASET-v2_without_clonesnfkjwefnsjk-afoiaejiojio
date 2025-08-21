//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_PASSENGERS 5

typedef struct {
    char name[50];
    char bags[MAX_BAGS][50];
    int bagCount;
} Passenger;

typedef struct {
    Passenger passengers[MAX_PASSENGERS];
    int passengerCount;
} Flight;

void checkInPassenger(Flight* flight, const char* name) {
    if (flight->passengerCount < MAX_PASSENGERS) {
        strcpy(flight->passengers[flight->passengerCount].name, name);
        flight->passengers[flight->passengerCount].bagCount = 0;
        flight->passengerCount++;
        printf("Checked in %s.\n", name);
    } else {
        printf("Flight is full. Cannot check in %s.\n", name);
    }
}

void addBagToPassenger(Passenger* passenger, const char* bagName) {
    if (passenger->bagCount < MAX_BAGS) {
        strcpy(passenger->bags[passenger->bagCount], bagName);
        passenger->bagCount++;
        printf("Added bag '%s' for passenger %s.\n", bagName, passenger->name);
    } else {
        printf("Passenger %s has too many bags!\n", passenger->name);
    }
}

void simulateBaggageHandling(Flight* flight) {
    for (int i = 0; i < flight->passengerCount; i++) {
        Passenger* passenger = &flight->passengers[i];

        // Simulating loading bags onto the aircraft
        for (int j = 0; j < passenger->bagCount; j++) {
            if (rand() % 10 < 2) { // 20% chance of baggage issue
                printf("Baggage issue with bag '%s' for passenger %s!\n", passenger->bags[j], passenger->name);
            } else {
                printf("Loaded bag '%s' for passenger %s onto the aircraft.\n", passenger->bags[j], passenger->name);
            }
        }
    }
}

void simulateArrival(Flight* flight) {
    for (int i = 0; i < flight->passengerCount; i++) {
        Passenger* passenger = &flight->passengers[i];

        // Simulate offloading bags on arrival
        for (int j = 0; j < passenger->bagCount; j++) {
            if (rand() % 10 < 2) { // 20% chance of lost baggage
                printf("Lost bag '%s' for passenger %s upon arrival!\n", passenger->bags[j], passenger->name);
            } else {
                printf("Offloaded bag '%s' for passenger %s upon arrival.\n", passenger->bags[j], passenger->name);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Flight flight;
    flight.passengerCount = 0;

    // Simulating passengers checking in
    checkInPassenger(&flight, "Alice");
    checkInPassenger(&flight, "Bob");
    checkInPassenger(&flight, "Charlie");
    
    // Adding bags for each passenger
    addBagToPassenger(&flight.passengers[0], "Alice's suitcase");
    addBagToPassenger(&flight.passengers[0], "Alice's handbag");
    addBagToPassenger(&flight.passengers[1], "Bob's backpack");
    addBagToPassenger(&flight.passengers[2], "Charlie's duffel bag");

    // Simulating baggage handling (loading onto aircraft)
    simulateBaggageHandling(&flight);

    // Simulating arrival
    printf("\n--- Arrival at Destination ---\n");
    simulateArrival(&flight);

    return 0;
}