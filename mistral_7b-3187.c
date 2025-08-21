//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE 50
#define MAX_FLIGHTS 10

struct baggage {
    char tag[5];
    int weight;
};

struct flight {
    char code[3];
    int arrivals[MAX_BAGGAGE];
    int num_baggage;
};

struct airport {
    struct baggage baggage[MAX_BAGGAGE];
    struct flight flights[MAX_FLIGHTS];
    int num_baggage;
    int num_flights;
};

struct airport my_airport;

void print_baggage() {
    printf("Baggage:\n");
    for (int i = 0; i < my_airport.num_baggage; i++) {
        printf("Tag %s, Weight %d\n", my_airport.baggage[i].tag, my_airport.baggage[i].weight);
    }
}

void print_flights() {
    printf("\nFlights:\n");
    for (int i = 0; i < my_airport.num_flights; i++) {
        printf("Flight %s:\n", my_airport.flights[i].code);
        for (int j = 0; j < my_airport.flights[i].num_baggage; j++) {
            printf("Tag %s\n", my_airport.baggage[my_airport.flights[i].arrivals[j]].tag);
        }
    }
}

void simulate_arrival(char *flight_code) {
    int new_baggage = rand() % MAX_BAGGAGE;
    int weight = rand() % 50 + 1;

    strcpy(my_airport.baggage[new_baggage].tag, flight_code);
    my_airport.baggage[new_baggage].weight = weight;
    my_airport.num_baggage++;

    int flight_index = -1;
    for (int i = 0; i < my_airport.num_flights; i++) {
        if (strcmp(my_airport.flights[i].code, flight_code) == 0) {
            flight_index = i;
            break;
        }
    }

    if (flight_index == -1) {
        strcpy(my_airport.flights[my_airport.num_flights].code, flight_code);
        my_airport.num_flights++;
    }

    my_airport.flights[flight_index].arrivals[my_airport.flights[flight_index].num_baggage] = new_baggage;
    my_airport.flights[flight_index].num_baggage++;
}

int main() {
    srand(time(NULL));

    my_airport.num_baggage = 0;
    my_airport.num_flights = 0;

    char flight_codes[MAX_FLIGHTS][3] = { "AB", "AC", "BA", "BC", "CA", "CB" };

    for (int i = 0; i < 10; i++) {
        char flight_code[3];
        strcpy(flight_code, flight_codes[rand() % 6]);
        simulate_arrival(flight_code);
    }

    print_baggage();
    print_flights();

    return 0;
}