//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int time_to_destination;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].time_to_destination = rand() % 10; // Time in minutes
    }
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = i;
    }
}

void print_bag_info(int bag_index) {
    printf("Bag %d is destined for location %d and will take %d minutes to arrive.\n",
           bag_index, bags[bag_index].destination, bags[bag_index].time_to_destination);
}

void sort_bags(int start_index, int end_index) {
    int i, j;
    Bag temp;
    for (i = start_index; i < end_index; i++) {
        for (j = i + 1; j < end_index; j++) {
            if (bags[j].time_to_destination < bags[i].time_to_destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void handle_bag(int bag_index) {
    int destination = bags[bag_index].destination;
    int time_to_destination = bags[bag_index].time_to_destination;
    printf("Bag %d is being routed to location %d and will arrive in %d minutes.\n",
           bag_index, destination, time_to_destination);
    sleep(time_to_destination);
    printf("Bag %d has arrived at location %d.\n", bag_index, destination);
}

int main() {
    int i, j;
    initialize();
    for (i = 0; i < NUM_BAGS; i++) {
        handle_bag(i);
    }
    return 0;
}