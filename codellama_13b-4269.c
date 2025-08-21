//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
/*
 * Airport Baggage Handling Simulation
 *
 * This program simulates the baggage handling process at an airport.
 * It takes in the number of passengers and the number of bags per passenger as input.
 * It then randomly assigns each passenger to a gate and calculates the total weight of their bags.
 * The program then prints out the total weight of all the bags and the average weight per passenger.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSENGERS 100
#define MAX_BAGS 5

// Struct to represent a passenger
typedef struct {
    int passenger_id;
    int gate_num;
    int num_bags;
    int bag_weight[MAX_BAGS];
} passenger_t;

// Function to calculate the total weight of all the bags for a given passenger
int calculate_total_weight(passenger_t *passenger) {
    int total_weight = 0;
    for (int i = 0; i < passenger->num_bags; i++) {
        total_weight += passenger->bag_weight[i];
    }
    return total_weight;
}

// Function to print out the baggage information for a given passenger
void print_baggage_info(passenger_t *passenger) {
    printf("Passenger %d: Gate %d, %d bags, total weight %d\n", passenger->passenger_id, passenger->gate_num, passenger->num_bags, calculate_total_weight(passenger));
}

int main() {
    srand(time(NULL));

    // Initialize the passenger array
    passenger_t passengers[MAX_PASSENGERS];

    // Generate the passengers and their bags
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].passenger_id = i + 1;
        passengers[i].gate_num = rand() % 10 + 1;
        passengers[i].num_bags = rand() % MAX_BAGS + 1;
        for (int j = 0; j < passengers[i].num_bags; j++) {
            passengers[i].bag_weight[j] = rand() % 50 + 1;
        }
    }

    // Print out the baggage information for each passenger
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        print_baggage_info(&passengers[i]);
    }

    // Calculate the total weight of all the bags
    int total_weight = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        total_weight += calculate_total_weight(&passengers[i]);
    }

    // Print out the average weight per passenger
    printf("Total weight: %d\nAverage weight per passenger: %d\n", total_weight, total_weight / MAX_PASSENGERS);

    return 0;
}