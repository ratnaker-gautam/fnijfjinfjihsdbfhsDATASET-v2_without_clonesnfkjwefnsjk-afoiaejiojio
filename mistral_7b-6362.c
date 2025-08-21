//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_NAME_LEN 30
#define MAX_DEST_LEN 20
#define MAX_WEIGHT 50

typedef struct {
    char name[MAX_NAME_LEN];
    char dest[MAX_DEST_LEN];
    int weight;
} Bag;

typedef struct {
    int id;
    Bag bags[MAX_BAGS];
    int num_bags;
} Flight;

typedef struct {
    int id;
    Flight flights[MAX_FLIGHTS];
    int num_flights;
} Airport;

void generate_random_bag(Bag* bag) {
    sprintf(bag->name, "Passenger %d", rand() % 100 + 1);
    sprintf(bag->dest, "City %d", rand() % 5 + 1);
    bag->weight = rand() % (MAX_WEIGHT + 1);
}

void add_bag_to_flight(Flight* flight, Bag bag) {
    flight->bags[flight->num_bags] = bag;
    flight->num_bags++;
}

void add_flight_to_airport(Airport* airport, Flight flight) {
    airport->flights[airport->num_flights] = flight;
    airport->num_flights++;
}

void print_bag(Bag bag) {
    printf("Bag %s (%s) weighs %d kg\n", bag.name, bag.dest, bag.weight);
}

void print_flight(Flight flight) {
    printf("Flight %d:\n", flight.id);
    for (int i = 0; i < flight.num_bags; i++) {
        print_bag(flight.bags[i]);
    }
}

void print_airport(Airport airport) {
    printf("Airport:\n");
    for (int i = 0; i < airport.num_flights; i++) {
        print_flight(airport.flights[i]);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Airport airport;
    airport.num_flights = 0;

    for (int i = 0; i < 5; i++) {
        Flight flight;
        flight.id = i + 1;
        generate_random_bag(&flight.bags[0]);
        add_bag_to_flight(&flight, (Bag) {
            .name = "Luggage of Mr. FunnyPants",
            .dest = "Funnyville",
            .weight = MAX_WEIGHT
        });
        add_flight_to_airport(&airport, flight);
    }

    print_airport(airport);

    return 0;
}