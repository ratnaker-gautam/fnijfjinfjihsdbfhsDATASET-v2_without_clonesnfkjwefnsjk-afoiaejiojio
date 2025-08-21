//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_AIRPORTS 5

typedef struct {
    int flight_number;
    int origin_airport;
    int destination_airport;
    int num_bags;
} Flight;

typedef struct {
    int airport_code;
    char airport_name[50];
} Airport;

typedef struct {
    int flight_number;
    int airport_code;
    int baggage_claim_number;
} Bag;

void generate_flights(Flight flights[], int num_flights) {
    srand(time(NULL));
    for (int i = 0; i < num_flights; i++) {
        flights[i].flight_number = rand() % 1000 + 1;
        flights[i].origin_airport = rand() % MAX_AIRPORTS + 1;
        flights[i].destination_airport = rand() % MAX_AIRPORTS + 1;
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags(Bag bags[], int num_bags) {
    srand(time(NULL));
    for (int i = 0; i < num_bags; i++) {
        bags[i].flight_number = rand() % 1000 + 1;
        bags[i].airport_code = rand() % MAX_AIRPORTS + 1;
        bags[i].baggage_claim_number = rand() % 100 + 1;
    }
}

void print_flight_info(Flight flight) {
    printf("Flight %d from %s to %s with %d bags\n", flight.flight_number, flight.origin_airport, flight.destination_airport, flight.num_bags);
}

void print_bag_info(Bag bag) {
    printf("Bag for flight %d at airport %s (claim %d)\n", bag.flight_number, bag.airport_code, bag.baggage_claim_number);
}

int main() {
    Airport airports[MAX_AIRPORTS];
    Flight flights[MAX_FLIGHTS];
    Bag bags[MAX_BAGS];

    generate_flights(flights, MAX_FLIGHTS);
    generate_bags(bags, MAX_BAGS);

    for (int i = 0; i < MAX_AIRPORTS; i++) {
        sprintf(airports[i].airport_name, "Airport %d", i + 1);
    }

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        print_flight_info(flights[i]);
        printf("Arriving at airport %s\n", airports[flights[i].destination_airport - 1].airport_name);
    }

    for (int i = 0; i < MAX_BAGS; i++) {
        print_bag_info(bags[i]);
    }

    return 0;
}