//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define MAX_FLIGHTS 10
#define MAX_BAGS_PER_FLIGHT 20

typedef struct {
    int flight_number;
    int carousel_number;
    int time_to_arrive;
} Flight;

typedef struct {
    int num_bags;
    int bags[MAX_BAGS_PER_FLIGHT];
} FlightBaggage;

void generate_random_flight(Flight* flight) {
    flight->flight_number = rand() % MAX_FLIGHTS + 1;
    flight->carousel_number = rand() % NUM_CAROUSELS;
    flight->time_to_arrive = rand() % 60;
}

void print_flight(Flight* flight) {
    printf("Flight %d will arrive at carousel %d in %d seconds.\n", flight->flight_number, flight->carousel_number, flight->time_to_arrive);
}

void generate_random_baggage(FlightBaggage* baggage) {
    baggage->num_bags = rand() % MAX_BAGS_PER_FLIGHT + 1;
    for (int i = 0; i < baggage->num_bags; i++) {
        baggage->bags[i] = rand() % NUM_BAGS + 1;
    }
}

void print_baggage(FlightBaggage* baggage) {
    printf("Flight %d has %d bags:\n", baggage->bags[0], baggage->num_bags);
    for (int i = 0; i < baggage->num_bags; i++) {
        printf("%d ", baggage->bags[i]);
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    srand(time(NULL));

    FlightBaggage baggage[MAX_FLIGHTS];
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        generate_random_baggage(&baggage[i]);
    }

    Flight flight;
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        generate_random_flight(&flight);
        printf("Flight %d information:\n", flight.flight_number);
        print_flight(&flight);
        print_baggage(&baggage[flight.flight_number - 1]);
    }

    return 0;
}