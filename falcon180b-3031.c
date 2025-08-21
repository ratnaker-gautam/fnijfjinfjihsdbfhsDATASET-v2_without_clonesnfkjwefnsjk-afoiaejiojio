//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 20
#define MAX_TOTES 10
#define MAX_VEHICLES 5

typedef struct {
    int flight_number;
    int destination;
    int num_bags;
} Flight;

typedef struct {
    int flight_number;
    int tote_number;
} Tote;

typedef struct {
    int vehicle_number;
    int tote_number;
} Vehicle;

Flight flights[MAX_FLIGHTS];
Tote totes[MAX_TOTES];
Vehicle vehicles[MAX_VEHICLES];

int num_flights = 0;
int num_totes = 0;
int num_vehicles = 0;

void generate_flights() {
    srand(time(NULL));
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % 10 + 1;
        flights[i].num_bags = rand() % 5 + 1;
    }
}

void generate_totes() {
    srand(time(NULL));
    for (int i = 0; i < MAX_TOTES; i++) {
        totes[i].flight_number = rand() % MAX_FLIGHTS + 1;
        totes[i].tote_number = i + 1;
    }
}

void generate_vehicles() {
    srand(time(NULL));
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].vehicle_number = i + 1;
        vehicles[i].tote_number = rand() % MAX_TOTES + 1;
    }
}

void print_flights() {
    for (int i = 0; i < num_flights; i++) {
        printf("Flight %d is headed to destination %d with %d bags.\n", flights[i].flight_number, flights[i].destination, flights[i].num_bags);
    }
}

void print_totes() {
    for (int i = 0; i < num_totes; i++) {
        printf("Tote %d contains bags for flight %d.\n", totes[i].tote_number, totes[i].flight_number);
    }
}

void print_vehicles() {
    for (int i = 0; i < num_vehicles; i++) {
        printf("Vehicle %d is carrying tote %d.\n", vehicles[i].vehicle_number, vehicles[i].tote_number);
    }
}

int main() {
    generate_flights();
    generate_totes();
    generate_vehicles();

    printf("Flight Schedule:\n");
    print_flights();

    printf("\nBaggage Totes:\n");
    print_totes();

    printf("\nBaggage Vehicles:\n");
    print_vehicles();

    return 0;
}