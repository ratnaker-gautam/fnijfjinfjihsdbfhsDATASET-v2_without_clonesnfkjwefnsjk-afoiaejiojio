//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_DESTINATIONS 100
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 5
#define MAX_BAG_COLORS 7
#define MAX_BAG_SHAPES 4

typedef struct {
    int flight_id;
    int destination_id;
    int bag_type;
    int bag_size;
    int bag_color;
    int bag_shape;
    int status;
} Bag;

typedef struct {
    int id;
    char name[20];
    char from[20];
    char to[20];
} Flight;

typedef struct {
    int id;
    char name[20];
} Destination;

Bag bags[MAX_BAGS];
Flight flights[MAX_FLIGHTS];
Destination destinations[MAX_DESTINATIONS];

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_id = rand() % MAX_FLIGHTS;
        bags[i].destination_id = rand() % MAX_DESTINATIONS;
        bags[i].bag_type = rand() % MAX_BAG_TYPES;
        bags[i].bag_size = rand() % MAX_BAG_SIZES;
        bags[i].bag_color = rand() % MAX_BAG_COLORS;
        bags[i].bag_shape = rand() % MAX_BAG_SHAPES;
        bags[i].status = 0;
    }
}

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i + 1;
        sprintf(flights[i].name, "Flight %d", i + 1);
        sprintf(flights[i].from, "City A");
        sprintf(flights[i].to, "City B");
    }
}

void generate_destinations() {
    int i;
    for (i = 0; i < MAX_DESTINATIONS; i++) {
        destinations[i].id = i + 1;
        sprintf(destinations[i].name, "City %d", i + 1);
    }
}

int main() {
    int i;
    srand(time(NULL));
    generate_bags();
    generate_flights();
    generate_destinations();

    return 0;
}