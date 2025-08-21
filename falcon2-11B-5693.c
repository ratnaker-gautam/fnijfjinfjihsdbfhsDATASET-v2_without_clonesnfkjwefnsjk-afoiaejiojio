//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void romeo(void);
void juliet(void);
void airportBaggageHandlingSimulation(void);

void romeo(void) {
    printf("Romeo: My only love sprung from my only hate!\n");
}

void juliet(void) {
    printf("Juliet: Too early seen unknown, and known too late!\n");
}

void airportBaggageHandlingSimulation(void) {
    srand(time(0));

    int numOfPassengers = rand() % 10 + 1;
    int numOfFlights = rand() % 10 + 1;
    int numOfAircraft = rand() % 10 + 1;
    int numOfLuggageHandlers = rand() % 10 + 1;

    printf("Airport Baggage Handling Simulation\n");
    printf("-------------------------------\n");
    printf("Number of Passengers: %d\n", numOfPassengers);
    printf("Number of Flights: %d\n", numOfFlights);
    printf("Number of Aircraft: %d\n", numOfAircraft);
    printf("Number of Luggage Handlers: %d\n", numOfLuggageHandlers);

    char passengers[numOfPassengers][20];
    char flights[numOfFlights][20];
    char aircraft[numOfAircraft][20];
    char luggageHandlers[numOfLuggageHandlers][20];

    for (int i = 0; i < numOfPassengers; i++) {
        sprintf(passengers[i], "Passenger %d", i + 1);
    }
    for (int i = 0; i < numOfFlights; i++) {
        sprintf(flights[i], "Flight %d", i + 1);
    }
    for (int i = 0; i < numOfAircraft; i++) {
        sprintf(aircraft[i], "Aircraft %d", i + 1);
    }
    for (int i = 0; i < numOfLuggageHandlers; i++) {
        sprintf(luggageHandlers[i], "Luggage Handler %d", i + 1);
    }

    printf("Passengers: ");
    for (int i = 0; i < numOfPassengers; i++) {
        printf("%s ", passengers[i]);
    }
    printf("\n");
    printf("Flights: ");
    for (int i = 0; i < numOfFlights; i++) {
        printf("%s ", flights[i]);
    }
    printf("\n");
    printf("Aircraft: ");
    for (int i = 0; i < numOfAircraft; i++) {
        printf("%s ", aircraft[i]);
    }
    printf("\n");
    printf("Luggage Handlers: ");
    for (int i = 0; i < numOfLuggageHandlers; i++) {
        printf("%s ", luggageHandlers[i]);
    }
    printf("\n");

    for (int i = 0; i < numOfPassengers; i++) {
        for (int j = 0; j < numOfFlights; j++) {
            printf("Passenger %d is flying on Flight %d\n", i + 1, j + 1);
        }
    }

    for (int i = 0; i < numOfFlights; i++) {
        for (int j = 0; j < numOfAircraft; j++) {
            printf("Flight %d is operated by Aircraft %d\n", i + 1, j + 1);
        }
    }

    for (int i = 0; i < numOfAircraft; i++) {
        for (int j = 0; j < numOfLuggageHandlers; j++) {
            printf("Aircraft %d is serviced by Luggage Handler %d\n", i + 1, j + 1);
        }
    }
}

int main(void) {
    airportBaggageHandlingSimulation();

    return 0;
}