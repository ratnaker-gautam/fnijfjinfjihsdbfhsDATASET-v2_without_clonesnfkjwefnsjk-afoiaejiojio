//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define NUM_FLIGHTS 10
#define MAX_BAGS_PER_FLIGHT 20

typedef struct {
    int flight_number;
    int destination;
    int num_bags;
} Flight;

typedef struct {
    int carousel_number;
    int num_bags;
} Carousel;

Flight flights[NUM_FLIGHTS];
Carousel carousels[NUM_CAROUSELS];

void generate_flights() {
    srand(time(0));

    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % 10 + 1;
        flights[i].num_bags = rand() % MAX_BAGS_PER_FLIGHT + 1;
    }
}

void generate_carousels() {
    srand(time(0));

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i].carousel_number = i + 1;
        carousels[i].num_bags = rand() % 5 + 1;
    }
}

void print_flights() {
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        printf("Flight %d is going to %d with %d bags\n", flights[i].flight_number, flights[i].destination, flights[i].num_bags);
    }
}

void print_carousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", carousels[i].carousel_number, carousels[i].num_bags);
    }
}

void main() {
    generate_flights();
    generate_carousels();

    printf("Flights:\n");
    print_flights();

    printf("\nCarousels:\n");
    print_carousels();
}