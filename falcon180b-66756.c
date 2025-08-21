//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10
#define MAX_DESTINATIONS 50

typedef struct {
    int flight_id;
    int destination;
} Flight;

typedef struct {
    int bag_id;
    int owner_id;
    int destination;
    int bag_type;
} Bag;

int main() {
    srand(time(NULL));

    // Initialize flights
    Flight flights[MAX_FLIGHTS];
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_id = i + 1;
        flights[i].destination = rand() % MAX_DESTINATIONS + 1;
    }

    // Initialize bags
    Bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].owner_id = rand() % MAX_BAGS + 1;
        bags[i].destination = rand() % MAX_DESTINATIONS + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
    }

    // Simulate baggage handling process
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d departing for %d\n", flights[i].flight_id, flights[i].destination);
        for (int j = 0; j < MAX_BAGS; j++) {
            if (bags[j].destination == flights[i].destination && bags[j].owner_id!= 0) {
                printf("Bag %d loaded onto Flight %d\n", bags[j].bag_id, flights[i].flight_id);
                bags[j].owner_id = 0;
            }
        }
    }

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d arrived at %d\n", flights[i].flight_id, flights[i].destination);
        for (int j = 0; j < MAX_BAGS; j++) {
            if (bags[j].destination == flights[i].destination && bags[j].owner_id == 0) {
                printf("Bag %d unloaded from Flight %d\n", bags[j].bag_id, flights[i].flight_id);
                bags[j].owner_id = rand() % MAX_BAGS + 1;
            }
        }
    }

    return 0;
}