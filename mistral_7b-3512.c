//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE 100
#define MAX_FLIGHTS 10

typedef struct {
    char flight_number[5];
    int arrival_time;
} Flight;

typedef struct {
    char tag[10];
    int weight;
} Baggage;

Flight flights[MAX_FLIGHTS];
Baggage baggage[MAX_BAGGAGE];
int num_baggage = 0;
int num_flights = 0;

void generate_flights() {
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        sprintf(flights[i].flight_number, "FL%02d", i + 1);
        flights[i].arrival_time = rand() % 100 + 1;
    }
}

void generate_baggage() {
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        sprintf(baggage[i].tag, "BA%03d", i + 1);
        baggage[i].weight = rand() % 50 + 1;
    }
}

void simulate_arrivals() {
    printf("\n--- SIMULATION --- \n");
    generate_flights();
    generate_baggage();

    clock_t start = clock();

    for (int i = 0; i < num_flights; i++) {
        int arrival_time = flights[i].arrival_time;
        printf("\nFlight %s arrived at time %d.\n", flights[i].flight_number, arrival_time);

        for (int j = 0; j < 5 && num_baggage < MAX_BAGGAGE; j++) {
            int baggage_index = rand() % (num_baggage + 1);
            printf("  Unloaded baggage tag %s (weight %d kg).\n", baggage[baggage_index].tag, baggage[baggage_index].weight);
            memmove(baggage, baggage + 1, (num_baggage - baggage_index) * sizeof(Baggage));
            num_baggage--;
        }
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nSimulation completed in %f seconds.\n", time_taken);
}

int main() {
    srand(time(NULL));
    num_flights = rand() % 5 + 5;
    simulate_arrivals();
    return 0;
}