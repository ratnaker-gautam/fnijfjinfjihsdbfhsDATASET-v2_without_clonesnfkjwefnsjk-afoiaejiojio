//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10

typedef struct {
    int flight_id;
    int destination;
    int num_bags;
} Flight;

typedef struct {
    int bag_id;
    int flight_id;
    char color[20];
    char shape[20];
    int weight;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_id = i + 1;
        flights[i].destination = rand() % 100;
        flights[i].num_bags = rand() % 50 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].flight_id = rand() % MAX_FLIGHTS + 1;
        sprintf(bags[i].color, "Color %d", rand() % MAX_BAG_TYPES + 1);
        sprintf(bags[i].shape, "Shape %d", rand() % MAX_BAG_TYPES + 1);
        bags[i].weight = rand() % 50 + 1;
    }
}

void print_flight(Flight flight) {
    printf("Flight %d is going to %d with %d bags.\n", flight.flight_id, flight.destination, flight.num_bags);
}

void print_bag(Bag bag) {
    printf("Bag %d is on flight %d. It is %s and weighs %d kg.\n", bag.bag_id, bag.flight_id, bag.color, bag.weight);
}

int main() {
    int i;
    srand(time(NULL));
    generate_flights();
    generate_bags();

    printf("Flight Schedule:\n");
    for (i = 0; i < MAX_FLIGHTS; i++) {
        print_flight(flights[i]);
    }

    printf("\nBaggage Information:\n");
    for (i = 0; i < MAX_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}