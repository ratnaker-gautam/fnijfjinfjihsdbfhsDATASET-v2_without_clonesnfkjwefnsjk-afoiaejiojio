//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 3
#define MAX_DESTINATIONS 10

typedef struct {
    int flight_number;
    int origin;
    int destination;
    int num_bags;
} Flight;

typedef struct {
    int flight_number;
    int bag_type;
    int destination;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].origin = rand() % MAX_DESTINATIONS + 1;
        flights[i].destination = rand() % MAX_DESTINATIONS + 1;
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].destination = rand() % MAX_DESTINATIONS + 1;
    }
}

void print_flights() {
    int i;
    printf("Flight Schedule:\n");
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: Origin %d, Destination %d, Number of Bags %d\n", flights[i].flight_number, flights[i].origin, flights[i].destination, flights[i].num_bags);
    }
}

void print_bags() {
    int i;
    printf("Baggage Information:\n");
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Flight %d, Bag Type %d, Destination %d\n", i + 1, bags[i].flight_number, bags[i].bag_type, bags[i].destination);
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