//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 50
#define MAX_BAG_TYPES 10
#define MAX_BAG_COLORS 7
#define MAX_BAG_SIZES 5
#define MAX_BAG_WEIGHTS 10

typedef struct {
    int flight_number;
    int destination;
    int status;
    int baggage_count;
    int *baggage_ids;
} Flight;

typedef struct {
    int id;
    int type;
    int color;
    int size;
    int weight;
    int owner_flight_id;
    int owner_flight_status;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % 100 + 1;
        flights[i].status = 0;
        flights[i].baggage_count = rand() % 10 + 1;
        flights[i].baggage_ids = malloc((flights[i].baggage_count) * sizeof(int));
    }
}

void generate_bags() {
    int i, j;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].type = rand() % MAX_BAG_TYPES + 1;
        bags[i].color = rand() % MAX_BAG_COLORS + 1;
        bags[i].size = rand() % MAX_BAG_SIZES + 1;
        bags[i].weight = rand() % MAX_BAG_WEIGHTS + 1;
        bags[i].owner_flight_id = 0;
        bags[i].owner_flight_status = 0;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: Destination %d, Status %d, Baggage Count %d\n", flights[i].flight_number, flights[i].destination, flights[i].status, flights[i].baggage_count);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Type %d, Color %d, Size %d, Weight %d, Owner Flight ID %d, Owner Flight Status %d\n", bags[i].id, bags[i].type, bags[i].color, bags[i].size, bags[i].weight, bags[i].owner_flight_id, bags[i].owner_flight_status);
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