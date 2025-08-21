//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GATES 5
#define NUM_TICKET_COUNTERS 3
#define NUM_BAGGAGE_HANDLERS 4

typedef struct {
    char name[50];
    int arrival_time;
    int baggage_count;
    char status[50];
} Passenger;

typedef struct {
    int gate_num;
    int ticket_counter_num;
    int baggage_handler_num;
} Airport;

void init_airport(Airport* airport) {
    srand(time(NULL));
    airport->gate_num = NUM_GATES;
    airport->ticket_counter_num = NUM_TICKET_COUNTERS;
    airport->baggage_handler_num = NUM_BAGGAGE_HANDLERS;
}

void add_passenger(Airport* airport, Passenger* passenger) {
    passenger->name[0] = 'P';
    passenger->arrival_time = rand() % 100 + 1;
    passenger->baggage_count = rand() % 3 + 1;
    sprintf(passenger->status, "%s arrived at Gate %d with %d pieces of baggage", passenger->name, rand() % airport->gate_num + 1, passenger->baggage_count);
}

void check_in_baggage(Airport* airport, Passenger* passenger) {
    passenger->status[0] = 'B';
    sprintf(passenger->status, "%s checked in baggage at Ticket Counter %d", passenger->name, rand() % airport->ticket_counter_num + 1);
}

void print_airport_state(Airport* airport) {
    printf("Airport State:\n");
    printf("Number of Gates: %d\n", airport->gate_num);
    printf("Number of Ticket Counters: %d\n", airport->ticket_counter_num);
    printf("Number of Baggage Handlers: %d\n", airport->baggage_handler_num);
    printf("\n");
}

void simulate_airport_operations(Airport* airport, int days) {
    Passenger passengers[days];
    for (int i = 0; i < days; i++) {
        Passenger* passenger = &passengers[i];
        init_airport(airport);
        add_passenger(airport, passenger);
        check_in_baggage(airport, passenger);
        printf("%s\n", passenger->status);
        print_airport_state(airport);
    }
}

int main() {
    Airport airport;
    init_airport(&airport);
    simulate_airport_operations(&airport, 7);
    return 0;
}