//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of bags that can be handled by the system
#define MAX_BAGS 100

// Define the maximum number of flights that can be handled by the system
#define MAX_FLIGHTS 10

// Define the maximum number of baggage handlers that can be assigned to a flight
#define MAX_HANDLERS 5

// Define the maximum weight of a bag that can be handled by the system
#define MAX_WEIGHT 50

// Define the maximum time that a bag can spend in the system
#define MAX_TIME 120

// Define the different types of events that can occur in the system
#define ARRIVAL 0
#define DEPARTURE 1
#define UNLOADING 2
#define LOADING 3

// Define the different states of a bag
#define WAITING 0
#define IN_TRANSIT 1
#define DELIVERED 2

// Define the different types of baggage handlers
#define CHECK_IN 0
#define UNLOADER 1
#define LOADER 2

// Declare the global variables
int num_bags = 0;
int num_flights = 0;
int num_handlers = 0;
int total_weight = 0;
int total_time = 0;
int current_time = 0;
int bag_queue[MAX_BAGS];
int flight_queue[MAX_FLIGHTS];
int handler_queue[MAX_HANDLERS];

// Declare the function prototypes
void initialize_system();
void generate_bags();
void generate_flights();
void generate_handlers();
void simulate_system();
void print_results();

int main() {
    // Initialize the system
    initialize_system();

    // Generate the bags
    generate_bags();

    // Generate the flights
    generate_flights();

    // Generate the handlers
    generate_handlers();

    // Simulate the system
    simulate_system();

    // Print the results
    print_results();

    return 0;
}

void initialize_system() {
    // Initialize the global variables
    num_bags = 0;
    num_flights = 0;
    num_handlers = 0;
    total_weight = 0;
    total_time = 0;
    current_time = 0;
    for (int i = 0; i < MAX_BAGS; i++) {
        bag_queue[i] = -1;
    }
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flight_queue[i] = -1;
    }
    for (int i = 0; i < MAX_HANDLERS; i++) {
        handler_queue[i] = -1;
    }
}

void generate_bags() {
    // Generate a random number of bags
    num_bags = rand() % MAX_BAGS + 1;

    // Generate the bags
    for (int i = 0; i < num_bags; i++) {
        // Generate a random weight for the bag
        int weight = rand() % MAX_WEIGHT + 1;

        // Add the bag to the queue
        bag_queue[i] = weight;
    }
}

void generate_flights() {
    // Generate a random number of flights
    num_flights = rand() % MAX_FLIGHTS + 1;

    // Generate the flights
    for (int i = 0; i < num_flights; i++) {
        // Generate a random departure time for the flight
        int departure_time = rand() % MAX_TIME + 1;

        // Add the flight to the queue
        flight_queue[i] = departure_time;
    }
}

void generate_handlers() {
    // Generate a random number of handlers
    num_handlers = rand() % MAX_HANDLERS + 1;

    // Generate the handlers
    for (int i = 0; i < num_handlers; i++) {
        // Generate a random type for the handler
        int type = rand() % 3;

        // Add the handler to the queue
        handler_queue[i] = type;
    }
}

void simulate_system() {
    // Initialize the current time
    current_time = 0;

    // While there are still bags in the system
    while (num_bags > 0) {
        // Check for any arrivals
        for (int i = 0; i < num_bags; i++) {
            if (bag_queue[i] >= 0 && bag_queue[i] <= current_time) {
                // The bag has arrived
                bag_queue[i] = IN_TRANSIT;
            }
        }

        // Check for any departures
        for (int i = 0; i < num_flights; i++) {
            if (flight_queue[i] >= 0 && flight_queue[i] <= current_time) {
                // The flight has departed
                flight_queue[i] = -1;
            }
        }

        // Unload any bags that are ready
        for (int i = 0; i < num_bags; i++) {
            if (bag_queue[i] == IN_TRANSIT) {
                // The bag is ready to be unloaded
                int handler = -1;

                // Find an available handler
                for (int j = 0; j < num_handlers; j++) {
                    if (handler_queue[j] == UNLOADER) {
                        handler = j;
                        break;
                    }
                }

                // If a handler is available, unload the bag
                if (handler >= 0) {
                    bag_queue[i] = WAITING;
                    handler_queue[handler] = -1;
                }
            }
        }

        // Load any bags that are ready
        for (int i = 0; i < num_bags; i++) {
            if (bag_queue[i] == WAITING) {
                // The bag is ready to be loaded
                int handler = -1;

                // Find an available handler
                for (int j = 0; j < num_handlers; j++) {
                    if (handler_queue[j] == LOADER) {
                        handler = j;
                        break;
                    }
                }

                // If a handler is available, load the bag
                if (handler >= 0) {
                    bag_queue[i] = DELIVERED;
                    handler_queue[handler] = -1;
                }
            }
        }

        // Increment the current time
        current_time++;
    }
}

void print_results() {
    // Print the total number of bags handled
    printf("Total number of bags handled: %d\n", num_bags);

    // Print the total weight of the bags handled
    printf("Total weight of the bags handled: %d\n", total_weight);

    // Print the total time spent handling the bags
    printf("Total time spent handling the bags: %d\n", total_time);
}