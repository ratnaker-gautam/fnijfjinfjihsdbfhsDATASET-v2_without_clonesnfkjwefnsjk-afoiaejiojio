//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_DESTINATIONS 10
#define NUM_BAGS_PER_FLIGHT 50
#define NUM_FLIGHTS_PER_DAY 20

typedef struct {
    int flight_number;
    int destination;
} Flight;

typedef struct {
    int bag_number;
    int flight_number;
    int destination;
} Bag;

int main() {
    srand(time(NULL));

    // Initialize flights
    Flight flights[NUM_FLIGHTS_PER_DAY];
    for (int i = 0; i < NUM_FLIGHTS_PER_DAY; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % MAX_DESTINATIONS + 1;
    }

    // Initialize bags
    Bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_number = i + 1;
        bags[i].flight_number = rand() % NUM_FLIGHTS_PER_DAY + 1;
        bags[i].destination = flights[bags[i].flight_number - 1].destination;
    }

    // Simulate baggage handling
    printf("Simulating baggage handling...\n");
    for (int i = 0; i < NUM_FLIGHTS_PER_DAY; i++) {
        printf("Flight %d departing for %d...\n", flights[i].flight_number, flights[i].destination);
        for (int j = 0; j < NUM_BAGS_PER_FLIGHT; j++) {
            int bag_number = (i * NUM_BAGS_PER_FLIGHT) + j + 1;
            printf("Bag %d loaded onto flight %d\n", bag_number, flights[i].flight_number);
        }
    }

    return 0;
}