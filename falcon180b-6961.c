//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

typedef struct {
    int flight_number;
    char destination[20];
    int num_bags;
} Flight;

typedef struct {
    int baggage_id;
    char owner_name[20];
    char destination[20];
} Baggage;

void generate_flights(Flight flights[], int num_flights) {
    for (int i = 0; i < num_flights; i++) {
        flights[i].flight_number = rand() % 1000 + 1;
        sprintf(flights[i].destination, "City %d", rand() % 100 + 1);
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_baggage(Baggage baggage[], int num_baggage) {
    for (int i = 0; i < num_baggage; i++) {
        baggage[i].baggage_id = rand() % 1000 + 1;
        sprintf(baggage[i].owner_name, "Passenger %d", rand() % 100 + 1);
        sprintf(baggage[i].destination, "City %d", rand() % 100 + 1);
    }
}

void print_flight(Flight flight) {
    printf("Flight Number: %d\n", flight.flight_number);
    printf("Destination: %s\n", flight.destination);
    printf("Number of Bags: %d\n", flight.num_bags);
}

void print_baggage(Baggage baggage) {
    printf("Baggage ID: %d\n", baggage.baggage_id);
    printf("Owner Name: %s\n", baggage.owner_name);
    printf("Destination: %s\n", baggage.destination);
}

int main() {
    srand(time(NULL));

    Flight flights[MAX_FLIGHTS];
    Baggage baggage[MAX_BAGS];

    int num_flights = rand() % 10 + 1;
    int num_baggage = rand() % 100 + 1;

    generate_flights(flights, num_flights);
    generate_baggage(baggage, num_baggage);

    printf("Flight Schedule:\n");
    for (int i = 0; i < num_flights; i++) {
        print_flight(flights[i]);
    }

    printf("\nBaggage Information:\n");
    for (int i = 0; i < num_baggage; i++) {
        print_baggage(baggage[i]);
    }

    return 0;
}