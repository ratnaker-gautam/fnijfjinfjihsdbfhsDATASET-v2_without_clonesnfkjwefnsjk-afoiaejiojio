//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_DESTINATIONS 100
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 5

typedef struct {
    int flight_id;
    char departure[20];
    char arrival[20];
    int num_bags;
} Flight;

typedef struct {
    int bag_id;
    char owner[20];
    char destination[20];
    char bag_type[10];
    int bag_size;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_id = i + 1;
        sprintf(flights[i].departure, "City %d", rand() % 10 + 1);
        sprintf(flights[i].arrival, "City %d", rand() % 10 + 1);
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        sprintf(bags[i].owner, "Passenger %d", rand() % 10 + 1);
        sprintf(bags[i].destination, "City %d", rand() % 10 + 1);
        sprintf(bags[i].bag_type, "Type %d", rand() % MAX_BAG_TYPES + 1);
        bags[i].bag_size = rand() % MAX_BAG_SIZES + 1;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: %s -> %s (%d bags)\n", flights[i].flight_id, flights[i].departure, flights[i].arrival, flights[i].num_bags);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Owner: %s, Destination: %s, Type: %s, Size: %d\n", bags[i].bag_id, bags[i].owner, bags[i].destination, bags[i].bag_type, bags[i].bag_size);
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