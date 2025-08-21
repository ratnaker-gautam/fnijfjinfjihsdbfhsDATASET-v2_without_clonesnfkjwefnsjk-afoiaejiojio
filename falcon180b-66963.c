//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50
#define NUM_CONVEYORS 5
#define CONVEYOR_SPEED 10
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    int destination;
    int conveyor;
    int time_to_destination;
} Bag;

void init_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        bags[i].conveyor = 0;
        bags[i].time_to_destination = rand() % 50 + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is on conveyor %d going to destination %d (%d seconds left)\n",
           bag.id, bag.conveyor, bag.destination, bag.time_to_destination);
}

void move_bag(Bag bags[], int num_bags, int conveyor_speed) {
    for (int i = 0; i < num_bags; i++) {
        if (bags[i].conveyor >= 0) {
            bags[i].time_to_destination--;
            if (bags[i].time_to_destination == 0) {
                bags[i].conveyor = -1;
                int destination = bags[i].destination;
                int j;
                for (j = 0; j < num_bags; j++) {
                    if (bags[j].destination == destination && bags[j].conveyor == -1) {
                        break;
                    }
                }
                bags[j].conveyor = i;
            }
        }
    }

    for (int i = 0; i < num_bags; i++) {
        if (bags[i].conveyor >= 0) {
            int next_conveyor = (bags[i].conveyor + 1) % NUM_CONVEYORS;
            if (next_conveyor!= bags[i].destination) {
                bags[i].conveyor = next_conveyor;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_iterations = 100;

    for (int i = 0; i < num_iterations; i++) {
        move_bag(bags, NUM_BAGS, CONVEYOR_SPEED);
    }

    return 0;
}