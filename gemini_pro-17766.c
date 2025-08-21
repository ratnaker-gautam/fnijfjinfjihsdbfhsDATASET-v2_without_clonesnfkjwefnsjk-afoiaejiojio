//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ARRIVALS_PER_MINUTE 1
#define DEPARTURES_PER_MINUTE 1
#define BAGS_PER_ARRIVAL 1
#define BAGS_PER_DEPARTURE 1
#define MAX_BAGS_IN_SYSTEM 100

typedef struct {
    int arrival_time;
    int departure_time;
    int bags;
} flight_t;

typedef struct {
    int time;
    int bags_arrived;
    int bags_departed;
    int bags_in_system;
} system_state_t;

void generate_flight(flight_t *flight) {
    flight->arrival_time = rand() % 60;
    flight->departure_time = flight->arrival_time + rand() % 60;
    flight->bags = rand() % 10;
}

void update_system_state(system_state_t *state, flight_t *flight) {
    state->time++;
    state->bags_arrived += flight->bags;
    state->bags_departed += flight->bags;
    state->bags_in_system = state->bags_arrived - state->bags_departed;
}

void print_system_state(system_state_t *state) {
    printf("Time: %d\n", state->time);
    printf("Bags arrived: %d\n", state->bags_arrived);
    printf("Bags departed: %d\n", state->bags_departed);
    printf("Bags in system: %d\n", state->bags_in_system);
}

int main() {
    srand(time(NULL));

    // Initialize the system state
    system_state_t state;
    state.time = 0;
    state.bags_arrived = 0;
    state.bags_departed = 0;
    state.bags_in_system = 0;

    // Generate a list of flights
    flight_t flights[100];
    for (int i = 0; i < 100; i++) {
        generate_flight(&flights[i]);
    }

    // Simulate the baggage handling system
    for (int i = 0; i < 100; i++) {
        // Update the system state
        update_system_state(&state, &flights[i]);

        // Print the system state
        print_system_state(&state);

        // Sleep for one minute
        sleep(1);
    }

    return 0;
}