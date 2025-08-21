//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 50

typedef struct {
    char flight_number[10];
    int num_bags;
} Flight;

typedef struct {
    char destination[20];
    int num_bags;
} Bag;

void generate_flights(Flight flights[], int num_flights) {
    for (int i = 0; i < num_flights; i++) {
        sprintf(flights[i].flight_number, "FLT%d", i + 1);
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        sprintf(bags[i].destination, "B%d", i + 1);
    }
}

int main() {
    Flight flights[MAX_FLIGHTS];
    Bag bags[MAX_BAGS];

    int num_flights = rand() % 10 + 1;
    int num_bags = rand() % 100 + 1;

    generate_flights(flights, num_flights);
    generate_bags(bags, num_bags);

    int num_lost_bags = 0;
    int num_delayed_bags = 0;

    for (int i = 0; i < num_bags; i++) {
        int flight_index = rand() % num_flights;
        Flight *flight = &flights[flight_index];

        Bag *bag = &bags[i];
        bag->destination[0] = 'A' + flight_index;

        if (flight->num_bags >= MAX_BAGS) {
            printf("Bag %s lost in flight %s\n", bag->destination, flight->flight_number);
            num_lost_bags++;
        } else {
            flight->num_bags++;
        }
    }

    for (int i = 0; i < num_flights; i++) {
        Flight *flight = &flights[i];

        if (flight->num_bags == 0) {
            printf("Flight %s delayed\n", flight->flight_number);
            num_delayed_bags += MAX_BAGS;
        }
    }

    printf("Total lost bags: %d\n", num_lost_bags);
    printf("Total delayed bags: %d\n", num_delayed_bags);

    return 0;
}