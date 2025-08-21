//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_COLORS 7

typedef struct {
    int flight_number;
    char destination[20];
    int num_of_bags;
} Flight;

typedef struct {
    int bag_type;
    int bag_color;
    char owner_name[20];
    int flight_number;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].destination, "Destination %d", i + 1);
        flights[i].num_of_bags = rand() % 10 + 1;
    }
}

void generate_bags() {
    int i, j;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].bag_color = rand() % MAX_BAG_COLORS + 1;
        sprintf(bags[i].owner_name, "Owner %d", i + 1);
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: %s (%d bags)\n", flights[i].flight_number, flights[i].destination, flights[i].num_of_bags);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Type %d, Color %d, Owner %s, Flight %d\n", i + 1, bags[i].bag_type, bags[i].bag_color, bags[i].owner_name, bags[i].flight_number);
    }
}

int main() {
    srand(time(NULL));

    generate_flights();
    generate_bags();

    printf("Flights:\n");
    print_flights();

    printf("\nBags:\n");
    print_bags();

    return 0;
}