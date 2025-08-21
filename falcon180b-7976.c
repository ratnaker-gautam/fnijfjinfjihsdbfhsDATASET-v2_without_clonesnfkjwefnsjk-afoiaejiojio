//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAGGAGES 5
#define MAX_WAIT_TIME 10

struct baggage {
    int flight;
    int destination;
};

struct flight {
    int flight_number;
    int source;
    int destination;
    int wait_time;
};

void generate_flights(struct flight flights[], int num_flights) {
    srand(time(NULL));
    for (int i = 0; i < num_flights; i++) {
        flights[i].flight_number = i + 1;
        flights[i].source = rand() % MAX_FLIGHTS;
        flights[i].destination = rand() % MAX_FLIGHTS;
        flights[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void generate_baggage(struct baggage baggages[], int num_baggage, int flight_number) {
    for (int i = 0; i < num_baggage; i++) {
        baggages[i].flight = flight_number;
        baggages[i].destination = rand() % MAX_FLIGHTS;
    }
}

void print_flight(struct flight flight) {
    printf("Flight %d from %d to %d with a wait time of %d minutes\n",
           flight.flight_number, flight.source, flight.destination, flight.wait_time);
}

void print_baggage(struct baggage baggage) {
    printf("Baggage for flight %d going to %d\n", baggage.flight, baggage.destination);
}

int main() {
    struct flight flights[MAX_FLIGHTS];
    generate_flights(flights, MAX_FLIGHTS);

    struct baggage baggages[MAX_BAGS];
    int num_baggage;

    while (1) {
        printf("Enter the number of bags to process (0 to quit): ");
        scanf("%d", &num_baggage);

        if (num_baggage == 0) {
            break;
        }

        int flight_number;
        printf("Enter the flight number: ");
        scanf("%d", &flight_number);

        generate_baggage(baggages, num_baggage, flight_number);

        for (int i = 0; i < num_baggage; i++) {
            printf("Baggage %d:\n", i + 1);
            print_baggage(baggages[i]);
        }

        int wait_time = flights[flight_number - 1].wait_time;
        printf("Flight %d will depart in %d minutes.\n", flight_number, wait_time);
        sleep(wait_time * 60);

        printf("Flight %d has departed.\n", flight_number);
    }

    return 0;
}