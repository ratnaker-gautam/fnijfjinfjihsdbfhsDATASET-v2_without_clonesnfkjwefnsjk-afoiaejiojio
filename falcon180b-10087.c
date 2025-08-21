//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_COLORS 7

typedef struct {
    int flight_number;
    int destination;
    int bag_count;
} Flight;

typedef struct {
    int flight_number;
    int bag_type;
    int bag_color;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % 100 + 1;
        flights[i].bag_count = rand() % 50 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].bag_color = rand() % MAX_BAG_COLORS + 1;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d is going to %d with %d bags.\n", flights[i].flight_number, flights[i].destination, flights[i].bag_count);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d is a %d type and is %d color.\n", i + 1, bags[i].bag_type, bags[i].bag_color);
    }
}

int main() {
    srand(time(NULL));

    generate_flights();
    generate_bags();

    print_flights();
    print_bags();

    return 0;
}