//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_FLIGHTS 50

struct Bag {
    int flight_number;
    int destination;
};

struct Flight {
    int flight_number;
    int origin;
    int destination;
};

void generate_flights(struct Flight flights[]) {
    int i;
    for (i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].origin = rand() % NUM_DESTINATIONS + 1;
        flights[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void generate_bags(struct Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_number = rand() % NUM_FLIGHTS + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void print_bag(struct Bag bag) {
    printf("Bag %d is going to %d\n", bag.flight_number, bag.destination);
}

int main() {
    srand(time(NULL));

    struct Bag bags[NUM_BAGS];
    struct Flight flights[NUM_FLIGHTS];

    generate_flights(flights);
    generate_bags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = 0; j < NUM_FLIGHTS; j++) {
            if (bags[i].flight_number == flights[j].flight_number &&
                bags[i].destination == flights[j].destination) {
                printf("Bag %d is on flight %d\n", bags[i].flight_number, flights[j].flight_number);
                break;
            }
        }
    }

    return 0;
}