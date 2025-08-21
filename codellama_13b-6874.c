//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGGAGE 10
#define MAX_BAGGAGE_WEIGHT 30
#define MAX_BAGGAGE_SIZE 20
#define MAX_PASSENGERS 100

typedef struct {
    int id;
    int weight;
    int size;
    int passenger_id;
} Baggage;

typedef struct {
    int id;
    int weight;
    int size;
} Passenger;

void print_baggage(Baggage b) {
    printf("Baggage ID: %d\n", b.id);
    printf("Weight: %d\n", b.weight);
    printf("Size: %d\n", b.size);
    printf("Passenger ID: %d\n", b.passenger_id);
}

void print_passenger(Passenger p) {
    printf("Passenger ID: %d\n", p.id);
    printf("Weight: %d\n", p.weight);
    printf("Size: %d\n", p.size);
}

void generate_baggage(Baggage *b) {
    b->id = rand() % 1000;
    b->weight = rand() % MAX_BAGGAGE_WEIGHT;
    b->size = rand() % MAX_BAGGAGE_SIZE;
    b->passenger_id = rand() % MAX_PASSENGERS;
}

void generate_passenger(Passenger *p) {
    p->id = rand() % 1000;
    p->weight = rand() % MAX_BAGGAGE_WEIGHT;
    p->size = rand() % MAX_BAGGAGE_SIZE;
}

int main() {
    srand(time(NULL));

    Baggage baggage[NUM_BAGGAGE];
    Passenger passengers[MAX_PASSENGERS];

    for (int i = 0; i < NUM_BAGGAGE; i++) {
        generate_baggage(&baggage[i]);
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        generate_passenger(&passengers[i]);
    }

    for (int i = 0; i < NUM_BAGGAGE; i++) {
        print_baggage(baggage[i]);
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        print_passenger(passengers[i]);
    }

    return 0;
}