//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_GATES 5

// Baggage
struct Baggage {
    int id;
    int flight_id;
    int gate_id;
    int status; // 0 = checked in, 1 = in transit, 2 = delivered
};

// Flight
struct Flight {
    int id;
    char destination[20];
    int departure_time;
    int arrival_time;
    int num_bags;
    struct Baggage bags[MAX_BAGS];
};

// Gate
struct Gate {
    int id;
    int num_bags;
    struct Baggage bags[MAX_BAGS];
};

// Airport
struct Airport {
    struct Flight flights[MAX_FLIGHTS];
    struct Gate gates[MAX_GATES];
    int num_bags;
    int num_flights;
    int num_gates;
};

// Initialize the airport
void init_airport(struct Airport *airport) {
    // Seed the random number generator
    srand(time(NULL));

    // Create flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        airport->flights[i].id = i;
        sprintf(airport->flights[i].destination, "Destination %d", i);
        airport->flights[i].departure_time = rand() % 1440; // 0 to 1439 minutes
        airport->flights[i].arrival_time = airport->flights[i].departure_time + rand() % 720; // 0 to 719 minutes
        airport->flights[i].num_bags = rand() % 100; // 0 to 99 bags

        // Create bags
        for (int j = 0; j < airport->flights[i].num_bags; j++) {
            airport->flights[i].bags[j].id = j;
            airport->flights[i].bags[j].flight_id = i;
            airport->flights[i].bags[j].gate_id = -1;
            airport->flights[i].bags[j].status = 0; // checked in
        }
    }

    // Create gates
    for (int i = 0; i < MAX_GATES; i++) {
        airport->gates[i].id = i;
        airport->gates[i].num_bags = 0;
    }

    // Set the number of bags, flights, and gates
    airport->num_bags = 0;
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        airport->num_bags += airport->flights[i].num_bags;
    }
    airport->num_flights = MAX_FLIGHTS;
    airport->num_gates = MAX_GATES;
}

// Print the airport status
void print_airport_status(struct Airport *airport) {
    // Print the flights
    printf("Flights:\n");
    for (int i = 0; i < airport->num_flights; i++) {
        printf("    Flight %d:\n", airport->flights[i].id);
        printf("        Destination: %s\n", airport->flights[i].destination);
        printf("        Departure time: %d\n", airport->flights[i].departure_time);
        printf("        Arrival time: %d\n", airport->flights[i].arrival_time);
        printf("        Number of bags: %d\n", airport->flights[i].num_bags);
    }

    // Print the gates
    printf("Gates:\n");
    for (int i = 0; i < airport->num_gates; i++) {
        printf("    Gate %d:\n", airport->gates[i].id);
        printf("        Number of bags: %d\n", airport->gates[i].num_bags);
    }

    // Print the number of bags
    printf("Total number of bags: %d\n", airport->num_bags);
}

// Check in a bag
void check_in_bag(struct Airport *airport, struct Baggage *bag) {
    // Find the flight for the bag
    struct Flight *flight = &airport->flights[bag->flight_id];

    // Add the bag to the flight
    flight->bags[flight->num_bags++] = *bag;

    // Update the total number of bags
    airport->num_bags++;
}

// Send a bag to a gate
void send_bag_to_gate(struct Airport *airport, struct Baggage *bag) {
    // Find the gate for the bag
    struct Gate *gate = &airport->gates[bag->gate_id];

    // Add the bag to the gate
    gate->bags[gate->num_bags++] = *bag;

    // Update the status of the bag
    bag->status = 1; // in transit
}

// Deliver a bag
void deliver_bag(struct Airport *airport, struct Baggage *bag) {
    // Update the status of the bag
    bag->status = 2; // delivered

    // Update the number of bags at the gate
    struct Gate *gate = &airport->gates[bag->gate_id];
    gate->num_bags--;
}

// Simulate the airport
void simulate_airport(struct Airport *airport) {
    // Check in bags
    for (int i = 0; i < airport->num_flights; i++) {
        struct Flight *flight = &airport->flights[i];
        for (int j = 0; j < flight->num_bags; j++) {
            check_in_bag(airport, &flight->bags[j]);
        }
    }

    // Send bags to gates
    for (int i = 0; i < airport->num_flights; i++) {
        struct Flight *flight = &airport->flights[i];
        for (int j = 0; j < flight->num_bags; j++) {
            struct Baggage *bag = &flight->bags[j];
            if (bag->gate_id != -1) {
                send_bag_to_gate(airport, bag);
            }
        }
    }

    // Deliver bags
    for (int i = 0; i < airport->num_gates; i++) {
        struct Gate *gate = &airport->gates[i];
        for (int j = 0; j < gate->num_bags; j++) {
            struct Baggage *bag = &gate->bags[j];
            deliver_bag(airport, bag);
        }
    }
}

// Main function
int main() {
    // Initialize the airport
    struct Airport airport;
    init_airport(&airport);

    // Print the initial airport status
    print_airport_status(&airport);

    // Simulate the airport
    simulate_airport(&airport);

    // Print the final airport status
    print_airport_status(&airport);

    return 0;
}