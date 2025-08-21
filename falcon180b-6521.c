//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5

typedef struct {
    int flight_id;
    int dest;
    int num_stops;
} Flight;

typedef struct {
    int bag_id;
    int weight;
    int fragility;
    int flight_id;
    int dest;
    int num_stops;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_id = i + 1;
        flights[i].dest = rand() % 10 + 1;
        flights[i].num_stops = rand() % 3 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].weight = rand() % 50 + 1;
        bags[i].fragility = rand() % 5 + 1;
        bags[i].flight_id = rand() % MAX_FLIGHTS + 1;
        bags[i].dest = flights[bags[i].flight_id - 1].dest;
        bags[i].num_stops = flights[bags[i].flight_id - 1].num_stops;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: Destination %d, Num Stops %d\n", flights[i].flight_id, flights[i].dest, flights[i].num_stops);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Weight %d, Fragility %d, Flight %d, Destination %d, Num Stops %d\n", bags[i].bag_id, bags[i].weight, bags[i].fragility, bags[i].flight_id, bags[i].dest, bags[i].num_stops);
    }
}

int main() {
    srand(time(NULL));
    generate_flights();
    generate_bags();
    print_flights();
    print_bags();
    return 0;
}