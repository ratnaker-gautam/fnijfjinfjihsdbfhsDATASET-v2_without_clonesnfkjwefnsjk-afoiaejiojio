//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 50
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 5
#define MAX_BAG_WEIGHTS 5

typedef struct {
    int flight_id;
    int bag_type;
    int bag_size;
    int bag_weight;
    bool is_priority;
} Bag;

Bag bags[MAX_BAGS];

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_id = rand() % MAX_FLIGHTS + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].bag_size = rand() % MAX_BAG_SIZES + 1;
        bags[i].bag_weight = rand() % MAX_BAG_WEIGHTS + 1;
        bags[i].is_priority = rand() % 2;
    }

    printf("Welcome to the airport baggage handling simulation!\n");
    printf("Please enter your name:\n");
    char name[50];
    scanf("%s", name);

    int num_flights = rand() % MAX_FLIGHTS + 1;
    printf("There are %d flights scheduled today.\n", num_flights);

    for (int i = 0; i < num_flights; i++) {
        int flight_id = rand() % MAX_FLIGHTS + 1;
        printf("Flight %d has arrived.\n", flight_id);

        for (int j = 0; j < MAX_BAGS; j++) {
            if (bags[j].flight_id == flight_id) {
                printf("Bag %d has been checked in for Flight %d.\n", j + 1, flight_id);
            }
        }

        printf("Flight %d has departed.\n", flight_id);
    }

    return 0;
}