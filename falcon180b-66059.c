//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define MAX_DELAY 10

struct flight {
    char origin[20];
    char destination[20];
    int num_bags;
};

struct bag {
    char id[10];
    int flight_num;
    int delay;
};

void generate_flights(struct flight flights[]) {
    int i;

    for (i = 0; i < NUM_FLIGHTS; i++) {
        sprintf(flights[i].origin, "City%d", i + 1);
        sprintf(flights[i].destination, "City%d", rand() % NUM_FLIGHTS + 1);
        flights[i].num_bags = rand() % NUM_BAGS + 1;
    }
}

void generate_bags(struct bag bags[]) {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        sprintf(bags[i].id, "Bag%d", i + 1);
        bags[i].flight_num = rand() % NUM_FLIGHTS;
        bags[i].delay = rand() % MAX_DELAY;
    }
}

void display_flight(struct flight flight) {
    printf("Flight %s -> %s (%d bags)\n", flight.origin, flight.destination, flight.num_bags);
}

void display_bag(struct bag bag) {
    printf("Bag %s Flight %d Delayed by %d minutes\n", bag.id, bag.flight_num, bag.delay);
}

int main() {
    struct flight flights[NUM_FLIGHTS];
    struct bag bags[NUM_BAGS];

    srand(time(NULL));

    generate_flights(flights);
    generate_bags(bags);

    printf("Flight Schedule:\n");
    int i;
    for (i = 0; i < NUM_FLIGHTS; i++) {
        display_flight(flights[i]);
    }

    printf("\nBaggage Handling:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        display_bag(bags[i]);
    }

    return 0;
}