//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_FLIGHTS 10

typedef struct {
    int id;
    int weight;
    int destination;
} bag;

typedef struct {
    int id;
    int speed;
    int capacity;
    int num_bags;
    bag *bags;
} conveyor;

typedef struct {
    int id;
    int num_bags;
    bag *bags;
} flight;

void initialize_bags(bag *bags, int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = rand() % NUM_FLIGHTS;
    }
}

void initialize_conveyors(conveyor *conveyors, int num_conveyors) {
    for (int i = 0; i < num_conveyors; i++) {
        conveyors[i].id = i;
        conveyors[i].speed = rand() % 10 + 1;
        conveyors[i].capacity = rand() % 50 + 1;
        conveyors[i].num_bags = 0;
        conveyors[i].bags = NULL;
    }
}

void initialize_flights(flight *flights, int num_flights) {
    for (int i = 0; i < num_flights; i++) {
        flights[i].id = i;
        flights[i].num_bags = 0;
        flights[i].bags = NULL;
    }
}

void add_bag_to_conveyor(conveyor *conveyor, bag *bag) {
    if (conveyor->num_bags < conveyor->capacity) {
        conveyor->bags[conveyor->num_bags] = *bag;
        conveyor->num_bags++;
    }
}

void remove_bag_from_conveyor(conveyor *conveyor, int bag_id) {
    int i;

    for (i = 0; i < conveyor->num_bags; i++) {
        if (conveyor->bags[i].id == bag_id) {
            break;
        }
    }

    if (i < conveyor->num_bags) {
        for (int j = i; j < conveyor->num_bags - 1; j++) {
            conveyor->bags[j] = conveyor->bags[j + 1];
        }
        conveyor->num_bags--;
    }
}

void move_bags_from_conveyor_to_flight(conveyor *conveyor, flight *flight) {
    int i;

    for (i = 0; i < conveyor->num_bags; i++) {
        if (conveyor->bags[i].destination == flight->id) {
            flight->bags[flight->num_bags] = conveyor->bags[i];
            flight->num_bags++;

            remove_bag_from_conveyor(conveyor, conveyor->bags[i].id);
            i--;
        }
    }
}

void simulate_baggage_handling(bag *bags, int num_bags, conveyor *conveyors, int num_conveyors, flight *flights, int num_flights) {
    int i, j;

    // Initialize the bags, conveyors, and flights.
    initialize_bags(bags, num_bags);
    initialize_conveyors(conveyors, num_conveyors);
    initialize_flights(flights, num_flights);

    // Add the bags to the conveyors.
    for (i = 0; i < num_bags; i++) {
        int conveyor_id = rand() % num_conveyors;
        add_bag_to_conveyor(&conveyors[conveyor_id], &bags[i]);
    }

    // Move the bags from the conveyors to the flights.
    for (i = 0; i < num_conveyors; i++) {
        for (j = 0; j < num_flights; j++) {
            move_bags_from_conveyor_to_flight(&conveyors[i], &flights[j]);
        }
    }

    // Print the results.
    printf("Bags:\n");
    for (i = 0; i < num_bags; i++) {
        printf("Bag %d: weight = %d, destination = %d\n", bags[i].id, bags[i].weight, bags[i].destination);
    }

    printf("\nConveyors:\n");
    for (i = 0; i < num_conveyors; i++) {
        printf("Conveyor %d: speed = %d, capacity = %d, num_bags = %d\n", conveyors[i].id, conveyors[i].speed, conveyors[i].capacity, conveyors[i].num_bags);
    }

    printf("\nFlights:\n");
    for (i = 0; i < num_flights; i++) {
        printf("Flight %d: num_bags = %d\n", flights[i].id, flights[i].num_bags);
    }
}

int main() {
    srand(time(NULL));

    bag bags[NUM_BAGS];
    conveyor conveyors[NUM_CONVEYORS];
    flight flights[NUM_FLIGHTS];

    simulate_baggage_handling(bags, NUM_BAGS, conveyors, NUM_CONVEYORS, flights, NUM_FLIGHTS);

    return 0;
}