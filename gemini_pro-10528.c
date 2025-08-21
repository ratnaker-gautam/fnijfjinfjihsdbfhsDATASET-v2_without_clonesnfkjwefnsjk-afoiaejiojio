//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

// Baggage types
enum bag_type {
    REGULAR,
    FRAGILE,
    OVERWEIGHT
};

// Flight status
enum flight_status {
    SCHEDULED,
    DELAYED,
    CANCELED
};

// Baggage item
struct bag {
    int id;
    enum bag_type type;
    int weight;
    int flight_num;
    enum flight_status status;
};

// Flight
struct flight {
    int num;
    char destination[30];
    time_t departure_time;
    enum flight_status status;
    struct bag *bags[MAX_BAGS];
    int num_bags;
};

// Baggage handling system
struct baggage_system {
    struct bag bags[MAX_BAGS];
    int num_bags;
    struct flight flights[MAX_FLIGHTS];
    int num_flights;
};

// Create a new baggage item
struct bag *create_bag(int id, enum bag_type type, int weight, int flight_num, enum flight_status status) {
    struct bag *bag = malloc(sizeof(struct bag));
    bag->id = id;
    bag->type = type;
    bag->weight = weight;
    bag->flight_num = flight_num;
    bag->status = status;
    return bag;
}

// Create a new flight
struct flight *create_flight(int num, char *destination, time_t departure_time, enum flight_status status) {
    struct flight *flight = malloc(sizeof(struct flight));
    flight->num = num;
    strcpy(flight->destination, destination);
    flight->departure_time = departure_time;
    flight->status = status;
    flight->num_bags = 0;
    return flight;
}

// Add a bag to a flight
void add_bag_to_flight(struct flight *flight, struct bag *bag) {
    flight->bags[flight->num_bags++] = bag;
}

// Initialize the baggage handling system
void init_baggage_system(struct baggage_system *system) {
    system->num_bags = 0;
    system->num_flights = 0;
}

// Add a bag to the baggage handling system
void add_bag(struct baggage_system *system, struct bag *bag) {
    system->bags[system->num_bags++] = *bag;
}

// Add a flight to the baggage handling system
void add_flight(struct baggage_system *system, struct flight *flight) {
    system->flights[system->num_flights++] = *flight;
}

// Print the baggage handling system
void print_baggage_system(struct baggage_system *system) {
    printf("Bags:\n");
    for (int i = 0; i < system->num_bags; i++) {
        printf("  %d %d %d %d %d\n", system->bags[i].id, system->bags[i].type, system->bags[i].weight, system->bags[i].flight_num, system->bags[i].status);
    }
    printf("Flights:\n");
    for (int i = 0; i < system->num_flights; i++) {
        printf("  %d %s %ld %d\n", system->flights[i].num, system->flights[i].destination, system->flights[i].departure_time, system->flights[i].status);
    }
}

int main() {
    // Initialize the baggage handling system
    struct baggage_system system;
    init_baggage_system(&system);

    // Create some bags
    struct bag bag1 = *create_bag(1, REGULAR, 20, 1, SCHEDULED);
    struct bag bag2 = *create_bag(2, FRAGILE, 10, 2, DELAYED);
    struct bag bag3 = *create_bag(3, OVERWEIGHT, 50, 3, CANCELED);

    // Add the bags to the baggage handling system
    add_bag(&system, &bag1);
    add_bag(&system, &bag2);
    add_bag(&system, &bag3);

    // Create some flights
    struct flight flight1 = *create_flight(1, "New York", time(NULL) + 3600, SCHEDULED);
    struct flight flight2 = *create_flight(2, "London", time(NULL) + 7200, DELAYED);
    struct flight flight3 = *create_flight(3, "Tokyo", time(NULL) + 10800, CANCELED);

    // Add the flights to the baggage handling system
    add_flight(&system, &flight1);
    add_flight(&system, &flight2);
    add_flight(&system, &flight3);

    // Print the baggage handling system
    print_baggage_system(&system);

    return 0;
}