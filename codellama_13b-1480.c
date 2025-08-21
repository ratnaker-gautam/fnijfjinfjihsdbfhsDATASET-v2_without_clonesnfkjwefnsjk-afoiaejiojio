//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_BAG_SIZE 300
#define MAX_BAG_COUNT 5
#define MAX_PASSENGERS 10

typedef struct {
    char name[50];
    int weight;
    int height;
    int width;
    int depth;
} Bag;

typedef struct {
    char name[50];
    int age;
    int weight;
    int height;
    int baggage_count;
    Bag baggage[MAX_BAG_COUNT];
} Passenger;

typedef struct {
    int capacity;
    int count;
    Passenger passengers[MAX_PASSENGERS];
} Flight;

void init_flight(Flight *flight, int capacity) {
    flight->capacity = capacity;
    flight->count = 0;
}

void add_passenger(Flight *flight, Passenger passenger) {
    if (flight->count >= flight->capacity) {
        printf("Flight is full\n");
        return;
    }

    flight->passengers[flight->count] = passenger;
    flight->count++;
}

void remove_passenger(Flight *flight, int index) {
    if (index < 0 || index >= flight->count) {
        printf("Invalid index\n");
        return;
    }

    for (int i = index; i < flight->count - 1; i++) {
        flight->passengers[i] = flight->passengers[i + 1];
    }

    flight->count--;
}

void print_passenger(Passenger passenger) {
    printf("Name: %s\n", passenger.name);
    printf("Age: %d\n", passenger.age);
    printf("Weight: %d\n", passenger.weight);
    printf("Height: %d\n", passenger.height);
    printf("Baggage count: %d\n", passenger.baggage_count);

    for (int i = 0; i < passenger.baggage_count; i++) {
        Bag bag = passenger.baggage[i];
        printf("  - Bag %d: %s\n", i + 1, bag.name);
        printf("    Weight: %d\n", bag.weight);
        printf("    Height: %d\n", bag.height);
        printf("    Width: %d\n", bag.width);
        printf("    Depth: %d\n", bag.depth);
    }
}

void print_flight(Flight flight) {
    printf("Flight: %d\n", flight.capacity);
    printf("Passengers: %d\n", flight.count);

    for (int i = 0; i < flight.count; i++) {
        Passenger passenger = flight.passengers[i];
        print_passenger(passenger);
    }
}

int main() {
    srand(time(NULL));

    Flight flight;
    init_flight(&flight, 10);

    for (int i = 0; i < 10; i++) {
        Passenger passenger;
        strcpy(passenger.name, "Passenger ");
        passenger.age = rand() % 100;
        passenger.weight = rand() % 500;
        passenger.height = rand() % 500;
        passenger.baggage_count = rand() % 5;

        for (int j = 0; j < passenger.baggage_count; j++) {
            Bag bag;
            strcpy(bag.name, "Bag ");
            bag.weight = rand() % 500;
            bag.height = rand() % 500;
            bag.width = rand() % 500;
            bag.depth = rand() % 500;

            passenger.baggage[j] = bag;
        }

        add_passenger(&flight, passenger);
    }

    print_flight(flight);

    return 0;
}