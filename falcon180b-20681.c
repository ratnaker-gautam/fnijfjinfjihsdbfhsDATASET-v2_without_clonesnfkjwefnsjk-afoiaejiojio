//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int time_to_destination;
} Destination;

void initialize_destinations(Destination* destinations) {
    int i;
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i].destination = i + 1;
        destinations[i].time_to_destination = rand() % 10 + 1;
    }
}

void print_bag_status(int bag_id, int current_location, int destination) {
    printf("Bag %d is currently at location %d and is destined for location %d.\n", bag_id, current_location, destination);
}

int main() {
    srand(time(NULL));

    int bags[NUM_BAGS];
    int current_location[NUM_BAGS];
    int destination[NUM_BAGS];

    initialize_destinations(destination);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i] = i + 1;
        current_location[i] = 0;
        destination[i] = rand() % NUM_DESTINATIONS + 1;
    }

    int num_rounds = 0;
    while (num_rounds < 20) {
        printf("Round %d:\n", num_rounds + 1);

        int num_moved_bags = 0;
        int j;
        for (j = 0; j < NUM_BAGS; j++) {
            if (current_location[j]!= destination[j]) {
                current_location[j]++;
                num_moved_bags++;
            }
        }

        if (num_moved_bags == 0) {
            num_rounds++;
        }

        printf("Bag status:\n");
        for (j = 0; j < NUM_BAGS; j++) {
            print_bag_status(bags[j], current_location[j], destination[j]);
        }
    }

    return 0;
}