//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_CAROUSELS 10

typedef struct {
    int flight_number;
    int carousel_number;
} Flight;

typedef struct {
    int destination;
    int carousel_number;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];
int num_flights = 0;
int num_bags = 0;

void add_flight(int flight_number, int carousel_number) {
    flights[num_flights++] = (Flight) {
       .flight_number = flight_number,
       .carousel_number = carousel_number
    };
}

void add_bag(int destination, int carousel_number) {
    bags[num_bags++] = (Bag) {
       .destination = destination,
       .carousel_number = carousel_number
    };
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_FLIGHTS; ++i) {
        add_flight(i + 1, rand() % MAX_CAROUSELS + 1);
    }

    for (i = 0; i < MAX_BAGS; ++i) {
        add_bag(rand() % MAX_FLIGHTS + 1, rand() % MAX_CAROUSELS + 1);
    }

    int current_flight = 0;
    while (current_flight < num_flights) {
        printf("Flight %d has arrived at carousel %d\n", flights[current_flight].flight_number, flights[current_flight].carousel_number);
        current_flight++;
        sleep(1);
    }

    int current_bag = 0;
    while (current_bag < num_bags) {
        int flight_number = bags[current_bag].destination;
        int carousel_number = bags[current_bag].carousel_number;

        while (flight_number!= flights[current_flight - 1].flight_number) {
            current_flight = (current_flight + 1) % num_flights;
        }

        printf("Bag for flight %d has been placed on carousel %d\n", flight_number, carousel_number);
        current_bag++;
        sleep(1);
    }

    return 0;
}