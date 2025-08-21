//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGGAGE 100
#define MAX_FLIGHTS 10

typedef struct {
    int id;
    char flightNumber[10];
    char destination[50];
    int weight; // in kg
    int isProcessed; // 0 = No, 1 = Yes
} Baggage;

typedef struct {
    int id;
    char flightNumber[10];
    int baggageCount;
    Baggage baggages[MAX_BAGGAGE];
} Flight;

Flight flights[MAX_FLIGHTS];
int flightCount = 0;

void addFlight(const char *flightNumber) {
    Flight newFlight;
    newFlight.id = flightCount + 1;
    strcpy(newFlight.flightNumber, flightNumber);
    newFlight.baggageCount = 0;
    
    flights[flightCount] = newFlight;
    flightCount++;
}

void addBaggageToFlight(int flightId, const char *destination, int weight) {
    if (flightId < flightCount) {
        Flight *flight = &flights[flightId];
        if (flight->baggageCount < MAX_BAGGAGE) {
            Baggage newBaggage;
            newBaggage.id = flight->baggageCount + 1;
            newBaggage.weight = weight;
            strcpy(newBaggage.destination, destination);
            strcpy(newBaggage.flightNumber, flight->flightNumber);
            newBaggage.isProcessed = 0; // Mark as unprocessed
            
            flight->baggages[flight->baggageCount] = newBaggage;
            flight->baggageCount++;
            printf("Added baggage ID %d to Flight %s.\n", newBaggage.id, flight->flightNumber);
        } else {
            printf("Cannot add more baggage to Flight %s. Max limit reached.\n", flight->flightNumber);
        }
    } else {
        printf("Error: Flight ID %d does not exist.\n", flightId);
    }
}

void processBaggage(int flightId) {
    if (flightId < flightCount) {
        Flight *flight = &flights[flightId];
        for (int i = 0; i < flight->baggageCount; i++) {
            if (flight->baggages[i].isProcessed == 0) {
                flight->baggages[i].isProcessed = 1; // Mark as processed
                printf("Processing baggage ID %d for Flight %s to %s weighing %dkg.\n", 
                        flight->baggages[i].id, flight->flightNumber, flight->baggages[i].destination, flight->baggages[i].weight);
            }
        }
    } else {
        printf("Error: Flight ID %d does not exist.\n", flightId);
    }
}

void displayFlights() {
    printf("\nAvailable Flights:\n");
    for (int i = 0; i < flightCount; i++) {
        printf("Flight ID: %d,\tFlight Number: %s,\tBaggage Count: %d\n", 
                flights[i].id, flights[i].flightNumber, flights[i].baggageCount);
    }
}

int main() {
    srand(time(NULL));
    
    addFlight("AB123");
    addFlight("CD456");
    
    for (int i = 0; i < 5; i++) {
        addBaggageToFlight(0, "New York", rand() % 30 + 5); // weight between 5 and 35 kg
        addBaggageToFlight(1, "Los Angeles", rand() % 30 + 5);
    }
    
    displayFlights();
    
    processBaggage(0);
    processBaggage(1);
    
    return 0;
}