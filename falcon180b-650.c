//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5

typedef struct {
    int flight_number;
    int num_bags;
    int bag_type[MAX_BAG_TYPES];
} Flight;

typedef struct {
    int bag_type;
    int flight_number;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].num_bags = rand() % 10 + 1;
        int j;
        for (j = 0; j < MAX_BAG_TYPES; j++) {
            flights[i].bag_type[j] = rand() % 2;
        }
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_type = rand() % 2;
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d has %d bags:\n", flights[i].flight_number, flights[i].num_bags);
        int j;
        for (j = 0; j < MAX_BAG_TYPES; j++) {
            if (flights[i].bag_type[j] == 1) {
                printf("- Type 1 bags\n");
            } else {
                printf("- Type 2 bags\n");
            }
        }
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d is a type %d bag for flight %d\n", i + 1, bags[i].bag_type, bags[i].flight_number);
    }
}

int main() {
    srand(time(0));
    generate_flights();
    generate_bags();
    print_flights();
    print_bags();
    return 0;
}