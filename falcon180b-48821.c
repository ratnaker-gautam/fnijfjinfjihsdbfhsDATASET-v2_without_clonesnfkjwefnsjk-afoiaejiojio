//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10
#define MAX_DESTINATIONS 100

typedef struct {
    int id;
    char origin;
    char destination;
    int num_bags;
} Flight;

typedef struct {
    int id;
    char type;
    int weight;
    int value;
    int flight_id;
    int destination;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i;
        flights[i].origin = 'A' + i % 26;
        flights[i].destination = 'A' + (i + 1) % 26;
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].type = 'A' + i % 10;
        bags[i].weight = rand() % 50 + 1;
        bags[i].value = rand() % 1000 + 1;
        bags[i].flight_id = rand() % MAX_FLIGHTS;
        bags[i].destination = flights[bags[i].flight_id].destination;
    }
}

void print_flight(Flight f) {
    printf("Flight %c%c: %c -> %c (%d bags)\n", f.id + 'A', f.id + 'A', f.origin, f.destination, f.num_bags);
}

void print_bag(Bag b) {
    printf("Bag %c: Type %c, Weight %dkg, Value $%d, Flight %c%c, Destination %c\n", b.id + 'A', b.type, b.weight, b.value, b.flight_id + 'A', b.flight_id + 'A', b.destination);
}

int main() {
    srand(time(NULL));
    generate_flights();
    generate_bags();

    printf("Flights:\n");
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        print_flight(flights[i]);
    }

    printf("\nBags:\n");
    for (i = 0; i < MAX_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}