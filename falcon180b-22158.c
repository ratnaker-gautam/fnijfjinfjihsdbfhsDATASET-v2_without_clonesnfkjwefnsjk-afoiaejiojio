//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_DESTINATIONS 100
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 5

typedef struct {
    int flight_number;
    char origin[50];
    char destination[50];
    int num_bags;
    int *bag_sizes;
} Flight;

typedef struct {
    int flight_number;
    int bag_type;
    int bag_size;
    int destination;
} Bag;

int main() {
    srand(time(NULL));

    Flight flights[MAX_FLIGHTS];
    Bag bags[MAX_BAGS];

    int num_flights = rand() % MAX_FLIGHTS + 1;
    int num_bags = rand() % MAX_BAGS + 1;

    for (int i = 0; i < num_flights; i++) {
        flights[i].flight_number = i + 1;
        strcpy(flights[i].origin, "Origin");
        strcpy(flights[i].destination, "Destination");
        flights[i].num_bags = rand() % MAX_BAGS + 1;
        flights[i].bag_sizes = malloc(flights[i].num_bags * sizeof(int));
        for (int j = 0; j < flights[i].num_bags; j++) {
            flights[i].bag_sizes[j] = rand() % MAX_BAG_SIZES + 1;
        }
    }

    for (int i = 0; i < num_bags; i++) {
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].bag_size = rand() % MAX_BAG_SIZES + 1;
        bags[i].destination = rand() % MAX_DESTINATIONS + 1;
    }

    printf("Flight Schedule:\n");
    for (int i = 0; i < num_flights; i++) {
        printf("Flight %d: %s -> %s, %d bags\n", flights[i].flight_number, flights[i].origin, flights[i].destination, flights[i].num_bags);
    }

    printf("\nBaggage Information:\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: Type %d, Size %d, Destination %d\n", i + 1, bags[i].bag_type, bags[i].bag_size, bags[i].destination);
    }

    return 0;
}