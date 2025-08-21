//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BAGS 100
#define MAX_CONVEYOR_LENGTH 10
#define MAX_BAGS_PER_CONVEYOR 5
#define DELAY_DURATION 1000000 // 1 second

typedef struct {
    char *destination;
    int conveyor_index;
    int time_to_destination;
} Bag;

Bag bags[NUM_BAGS];

void initialize_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = (char *)malloc(10 * sizeof(char));
        sprintf(bags[i].destination, "Destination%d", i + 1);
        bags[i].conveyor_index = -1;
        bags[i].time_to_destination = rand() % 10 + 1;
    }
}

void print_bag_info(Bag bag) {
    printf("Bag %s is on conveyor %d and will reach its destination in %d seconds.\n", bag.destination, bag.conveyor_index + 1, bag.time_to_destination);
}

void move_bag(Bag *bag, int direction) {
    if (bag->conveyor_index == -1) {
        bag->conveyor_index = rand() % MAX_CONVEYOR_LENGTH;
    }

    int new_index = (bag->conveyor_index + direction + MAX_CONVEYOR_LENGTH) % MAX_CONVEYOR_LENGTH;

    if (new_index < 0) {
        new_index += MAX_CONVEYOR_LENGTH;
    }

    if (new_index!= bag->conveyor_index) {
        bag->conveyor_index = new_index;
        bag->time_to_destination = rand() % 10 + 1;
    }
}

int main() {
    srand(time(NULL));
    initialize_bags();

    int num_iterations = 100;

    for (int i = 0; i < num_iterations; i++) {
        for (int j = 0; j < NUM_BAGS; j++) {
            Bag *bag = &bags[j];
            move_bag(bag, rand() % 2 - 1);
            print_bag_info(*bag);
            usleep(DELAY_DURATION);
        }
    }

    return 0;
}